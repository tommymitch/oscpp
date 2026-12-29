// The macOS and Linux version of SerialPort

#include "SerialPort.h"

#include <algorithm>
#include <atomic>
#include <cerrno>
#include <system_error>
#include <thread>

#include <fcntl.h>
#include <sys/file.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>

#ifdef __APPLE__
 #include <CoreFoundation/CoreFoundation.h>
 #include <IOKit/IOKitLib.h>
 #include <IOKit/serial/IOSerialKeys.h>
 #include <IOKit/serial/ioss.h>
#else
 #include <filesystem>
 #include <fstream>
#endif

namespace osc
{

namespace
{
    using Clock = std::chrono::steady_clock;

    // how long write() waits without any progress before giving up
    constexpr std::chrono::milliseconds writeTimeout { 1000 };

    // how long close() waits for data that has already been written to be sent
    constexpr std::chrono::milliseconds closeTimeout { 500 };

    std::string describe (const std::string& problem, int error)
    {
        return problem + ": " + std::system_category().message (error);
    }

    /** Returns the system's constant for a standard baud rate, or nothing if it isn't one. */
    std::optional<speed_t> getStandardBaudRate (int baudRate)
    {
        switch (baudRate)
        {
            case 300:     return B300;
            case 600:     return B600;
            case 1200:    return B1200;
            case 2400:    return B2400;
            case 4800:    return B4800;
            case 9600:    return B9600;
            case 19200:   return B19200;
            case 38400:   return B38400;
            case 57600:   return B57600;
            case 115200:  return B115200;
            case 230400:  return B230400;
           #ifdef __linux__
            case 460800:  return B460800;
            case 500000:  return B500000;
            case 576000:  return B576000;
            case 921600:  return B921600;
            case 1000000: return B1000000;
            case 1152000: return B1152000;
            case 1500000: return B1500000;
            case 2000000: return B2000000;
            case 2500000: return B2500000;
            case 3000000: return B3000000;
            case 3500000: return B3500000;
            case 4000000: return B4000000;
           #endif
            default:      return {};
        }
    }

    std::optional<tcflag_t> getDataBitsFlag (int dataBits)
    {
        switch (dataBits)
        {
            case 5:   return CS5;
            case 6:   return CS6;
            case 7:   return CS7;
            case 8:   return CS8;
            default:  return {};
        }
    }

    void setFlag (tcflag_t& flags, tcflag_t flag, bool shouldBeSet)
    {
        flags = shouldBeSet ? (flags | flag) : (flags & ~flag);
    }

    Status configure (int descriptor, const SerialPort::Settings& settings)
    {
        const auto dataBits = getDataBitsFlag (settings.dataBits);

        if (! dataBits)
            return Status::failed ("Serial ports can't use " + std::to_string (settings.dataBits) + " data bits");

        const auto standardBaudRate = getStandardBaudRate (settings.baudRate);

       #ifdef __APPLE__
        const auto isBaudRateAllowed = settings.baudRate > 0;
       #else
        const auto isBaudRateAllowed = standardBaudRate.has_value();
       #endif

        if (! isBaudRateAllowed)
            return Status::failed ("Baud rate not supported: " + std::to_string (settings.baudRate));

        termios options {};

        if (::tcgetattr (descriptor, &options) != 0)
            return Status::failed (describe ("Couldn't read the settings of " + settings.portName, errno));

        ::cfmakeraw (&options);
        options.c_cc[VMIN] = 1; // so that reading zero bytes only ever means that the port has gone
        options.c_cc[VTIME] = 0;

        options.c_cflag = (options.c_cflag & ~static_cast<tcflag_t> (CSIZE)) | *dataBits | CREAD | CLOCAL;
        setFlag (options.c_cflag, PARENB, settings.parity != SerialPort::Parity::NoParity);
        setFlag (options.c_cflag, PARODD, settings.parity == SerialPort::Parity::Odd);
        setFlag (options.c_cflag, CSTOPB, settings.stopBits == SerialPort::StopBits::Two);
        setFlag (options.c_cflag, CRTSCTS, settings.flowControl == SerialPort::FlowControl::Hardware);
        setFlag (options.c_iflag, IXON | IXOFF, settings.flowControl == SerialPort::FlowControl::Software);

        ::cfsetspeed (&options, standardBaudRate.value_or (B9600));

        if (::tcsetattr (descriptor, TCSANOW, &options) != 0)
            return Status::failed (describe ("Couldn't change the settings of " + settings.portName, errno));

       #ifdef __APPLE__
        if (! standardBaudRate)
        {
            auto speed = static_cast<speed_t> (settings.baudRate);

            if (::ioctl (descriptor, IOSSIOSPEED, &speed) == -1)
                return Status::failed (describe ("Baud rate not supported: " + std::to_string (settings.baudRate), errno));
        }
       #endif

        ::tcflush (descriptor, TCIOFLUSH); // ignore anything that arrived before it was set up
        return Status::ok();
    }
}

struct SerialPort::Implementation
{
    explicit Implementation (int openedDescriptor) : descriptor (openedDescriptor) {}

    ~Implementation()
    {
        // Closing can otherwise wait for a long time, if the device isn't accepting any more data.
        const auto deadline = Clock::now() + closeTimeout;
        int numberWaiting = 0;

        while (! hasFailed && ::ioctl (descriptor, TIOCOUTQ, &numberWaiting) == 0 && numberWaiting > 0 && Clock::now() < deadline)
            std::this_thread::sleep_for (std::chrono::milliseconds (1));

        ::tcflush (descriptor, TCIOFLUSH);
        ::ioctl (descriptor, TIOCNXCL);
        ::close (descriptor);
    }

    Implementation (const Implementation&) = delete;
    Implementation& operator= (const Implementation&) = delete;

    /** Returns true if the port is ready, or if it has an error to be read. This uses select() because
        poll() isn't supported for devices on macOS. */
    bool waitUntilReady (bool forWriting, std::chrono::milliseconds timeout) const
    {
        fd_set descriptors;
        FD_ZERO (&descriptors);
        FD_SET (descriptor, &descriptors);

        timeval time {};
        time.tv_sec = static_cast<decltype (time.tv_sec)> (timeout.count() / 1000);
        time.tv_usec = static_cast<decltype (time.tv_usec)> ((timeout.count() % 1000) * 1000);

        return ::select (descriptor + 1, forWriting ? nullptr : &descriptors, forWriting ? &descriptors : nullptr, nullptr, &time) > 0;
    }

    const int descriptor;
    std::atomic<bool> hasFailed { false };
};

SerialPort::SerialPort() = default;
SerialPort::~SerialPort() = default;

void SerialPort::close()                     { implementation.reset(); }
bool SerialPort::isOpen() const noexcept     { return implementation != nullptr; }

Status SerialPort::open (const Settings& settings)
{
    close();

    const auto descriptor = ::open (settings.portName.c_str(), O_RDWR | O_NOCTTY | O_NONBLOCK | O_CLOEXEC);

    if (descriptor == -1)
        return Status::failed (describe ("Couldn't open " + settings.portName, errno));

    if (! ::isatty (descriptor) || descriptor >= FD_SETSIZE)
    {
        const auto isSerialPort = ::isatty (descriptor) != 0;
        ::close (descriptor);
        return Status::failed (isSerialPort ? "Too many files are open" : settings.portName + " isn't a serial port");
    }

    // This only affects programs that also use a lock, but it works for some ports that ignore TIOCEXCL.
    // Not every system can lock a port, so any other error is ignored.
    if (::flock (descriptor, LOCK_EX | LOCK_NB) != 0 && errno == EWOULDBLOCK)
    {
        ::close (descriptor);
        return Status::failed (settings.portName + " is already in use");
    }

    auto newImplementation = std::make_unique<Implementation> (descriptor);
    ::ioctl (descriptor, TIOCEXCL); // stops other programs from opening it

    if (auto status = configure (descriptor, settings); ! status)
        return status;

    implementation = std::move (newImplementation);
    return Status::ok();
}

std::optional<size_t> SerialPort::read (char* destination, size_t maximumSize, std::chrono::milliseconds timeout, std::string& errorMessage)
{
    if (! isOpen())
    {
        errorMessage = "The serial port isn't open";
        return {};
    }

    if (! implementation->waitUntilReady (false, timeout))
        return 0;

    const auto size = ::read (implementation->descriptor, destination, maximumSize);

    if (size > 0)
        return static_cast<size_t> (size);

    if (size < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR))
        return 0;

    errorMessage = size == 0 ? "The serial port was disconnected" : describe ("The serial port stopped working", errno);
    implementation->hasFailed = true;
    return {};
}

bool SerialPort::write (const char* data, size_t size)
{
    if (! isOpen())
        return false;

    auto deadline = Clock::now() + writeTimeout;

    while (size > 0)
    {
        const auto numberWritten = ::write (implementation->descriptor, data, size);

        if (numberWritten > 0)
        {
            data += numberWritten;
            size -= static_cast<size_t> (numberWritten);
            deadline = Clock::now() + writeTimeout;
            continue;
        }

        if (numberWritten < 0 && errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR)
            return false;

        if (Clock::now() >= deadline || implementation->hasFailed)
            return false;

        implementation->waitUntilReady (true, std::chrono::milliseconds (20));
    }

    return true;
}

#ifdef __APPLE__

std::vector<std::string> SerialPort::getAvailablePorts()
{
    std::vector<std::string> names;
    io_iterator_t iterator = 0;

    // IOServiceGetMatchingServices releases the dictionary
    if (::IOServiceGetMatchingServices (MACH_PORT_NULL, ::IOServiceMatching (kIOSerialBSDServiceValue), &iterator) != KERN_SUCCESS)
        return names;

    while (const auto service = ::IOIteratorNext (iterator))
    {
        if (const auto path = ::IORegistryEntryCreateCFProperty (service, CFSTR (kIOCalloutDeviceKey), kCFAllocatorDefault, 0))
        {
            char name[1024] = {};

            if (::CFGetTypeID (path) == ::CFStringGetTypeID()
                && ::CFStringGetCString (static_cast<CFStringRef> (path), name, sizeof (name), kCFStringEncodingUTF8))
                names.emplace_back (name);

            ::CFRelease (path);
        }

        ::IOObjectRelease (service);
    }

    ::IOObjectRelease (iterator);
    std::sort (names.begin(), names.end());
    return names;
}

#else

std::vector<std::string> SerialPort::getAvailablePorts()
{
    namespace fs = std::filesystem;

    std::vector<std::string> names;
    std::error_code error;

    for (fs::directory_iterator entry ("/sys/class/tty", error), end; ! error && entry != end; entry.increment (error))
    {
        std::error_code ignored;

        if (! fs::exists (entry->path() / "device", ignored)) // consoles and other virtual terminals
            continue;

        // Linux lists some built-in ports that don't exist, which have a type of 0
        int type = -1;

        if (std::ifstream (entry->path() / "type") >> type && type == 0)
            continue;

        const auto name = "/dev/" + entry->path().filename().string();

        if (fs::exists (name, ignored))
            names.push_back (name);
    }

    std::sort (names.begin(), names.end());
    return names;
}

#endif

} // namespace osc

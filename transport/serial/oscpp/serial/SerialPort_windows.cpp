// The Windows version of SerialPort

#include "SerialPort.h"

#include <algorithm>
#include <system_error>

#ifndef NOMINMAX
 #define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
 #define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

namespace osc
{

namespace
{
    std::string describe (const std::string& problem, DWORD error)
    {
        return problem + ": " + std::system_category().message (static_cast<int> (error));
    }

    /** One read or write. These are "overlapped", as Windows otherwise makes writing wait for reading. */
    class Operation
    {
    public:
        Operation() : event (::CreateEventA (nullptr, TRUE, FALSE, nullptr)) {}

        ~Operation()
        {
            if (event != nullptr)
                ::CloseHandle (event);
        }

        Operation (const Operation&) = delete;
        Operation& operator= (const Operation&) = delete;

        bool isValid() const noexcept    { return event != nullptr; }

        /** Calls start (OVERLAPPED*), which should be ReadFile or WriteFile, then waits for it to finish
            and cancels it if it takes too long. Returns the error, or ERROR_SUCCESS. */
        template <typename Function>
        DWORD run (HANDLE handle, DWORD timeout, DWORD& numberOfBytes, Function&& start)
        {
            OVERLAPPED overlapped {};
            overlapped.hEvent = event;
            numberOfBytes = 0;

            if (! start (&overlapped))
            {
                if (const auto error = ::GetLastError(); error != ERROR_IO_PENDING)
                    return error;

                if (::WaitForSingleObject (event, timeout) != WAIT_OBJECT_0)
                    ::CancelIoEx (handle, &overlapped);
            }

            // even if it was cancelled, this has to wait until Windows has finished using the buffer
            return ::GetOverlappedResult (handle, &overlapped, &numberOfBytes, TRUE) ? ERROR_SUCCESS : ::GetLastError();
        }

    private:
        HANDLE event;
    };

    Status configure (HANDLE handle, const SerialPort::Settings& settings)
    {
        if (settings.dataBits < 5 || settings.dataBits > 8)
            return Status::failed ("Serial ports can't use " + std::to_string (settings.dataBits) + " data bits");

        if (settings.baudRate <= 0)
            return Status::failed ("Baud rate not supported: " + std::to_string (settings.baudRate));

        DCB options {};
        options.DCBlength = sizeof (options);

        if (! ::GetCommState (handle, &options))
            return Status::failed (describe ("Couldn't read the settings of " + settings.portName, ::GetLastError()));

        const auto useHardware = settings.flowControl == SerialPort::FlowControl::Hardware;
        const auto useSoftware = settings.flowControl == SerialPort::FlowControl::Software;

        options.BaudRate = static_cast<DWORD> (settings.baudRate);
        options.ByteSize = static_cast<BYTE> (settings.dataBits);
        options.StopBits = settings.stopBits == SerialPort::StopBits::Two ? TWOSTOPBITS : ONESTOPBIT;
        options.Parity = settings.parity == SerialPort::Parity::Even ? EVENPARITY
                       : settings.parity == SerialPort::Parity::Odd  ? ODDPARITY : NOPARITY;

        options.fBinary = TRUE;
        options.fParity = settings.parity != SerialPort::Parity::NoParity;
        options.fOutxCtsFlow = useHardware;
        options.fRtsControl = useHardware ? RTS_CONTROL_HANDSHAKE : RTS_CONTROL_ENABLE;
        options.fOutX = useSoftware;
        options.fInX = useSoftware;
        options.fDtrControl = DTR_CONTROL_ENABLE;
        options.fOutxDsrFlow = FALSE;
        options.fDsrSensitivity = FALSE;
        options.fErrorChar = FALSE;
        options.fNull = FALSE;
        options.fAbortOnError = FALSE;

        if (! ::SetCommState (handle, &options))
            return Status::failed (describe ("Couldn't change the settings of " + settings.portName, ::GetLastError()));

        ::SetupComm (handle, 16384, 16384); // this is only a suggestion, so it doesn't matter if it fails
        ::PurgeComm (handle, PURGE_RXCLEAR | PURGE_TXCLEAR); // ignore anything that arrived before it was set up
        return Status::ok();
    }
}

struct SerialPort::Implementation
{
    explicit Implementation (HANDLE openedHandle) : handle (openedHandle) {}
    ~Implementation()    { ::CloseHandle (handle); }

    Implementation (const Implementation&) = delete;
    Implementation& operator= (const Implementation&) = delete;

    /** Makes reading finish as soon as there is any data, or after the timeout if there isn't. */
    bool setReadTimeout (DWORD milliseconds)
    {
        if (milliseconds == readTimeout)
            return true;

        COMMTIMEOUTS timeouts {};
        timeouts.ReadIntervalTimeout = MAXDWORD;
        timeouts.ReadTotalTimeoutMultiplier = MAXDWORD;
        timeouts.ReadTotalTimeoutConstant = milliseconds;

        if (! ::SetCommTimeouts (handle, &timeouts))
            return false;

        readTimeout = milliseconds;
        return true;
    }

    const HANDLE handle;
    Operation reading, writing;
    DWORD readTimeout = 0;
    int baudRate = 0;
};

SerialPort::SerialPort() = default;
SerialPort::~SerialPort() = default;

void SerialPort::close()                     { implementation.reset(); }
bool SerialPort::isOpen() const noexcept     { return implementation != nullptr; }

Status SerialPort::open (const Settings& settings)
{
    close();

    // the prefix is needed for COM10 and above, and works for all of them
    const std::string prefix = "\\\\.\\";
    const auto path = settings.portName.compare (0, prefix.size(), prefix) == 0 ? settings.portName : prefix + settings.portName;

    const auto handle = ::CreateFileA (path.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);

    if (handle == INVALID_HANDLE_VALUE)
        return Status::failed (describe ("Couldn't open " + settings.portName, ::GetLastError()));

    auto newImplementation = std::make_unique<Implementation> (handle);

    if (! newImplementation->reading.isValid() || ! newImplementation->writing.isValid())
        return Status::failed ("Couldn't open " + settings.portName);

    if (auto status = configure (handle, settings); ! status)
        return status;

    newImplementation->baudRate = settings.baudRate;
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

    const auto milliseconds = static_cast<DWORD> (std::max<long long> (1, timeout.count()));

    if (! implementation->setReadTimeout (milliseconds))
    {
        errorMessage = describe ("The serial port stopped working", ::GetLastError());
        return {};
    }

    // the port has its own timeout, so the extra time is only in case its driver ignores that
    DWORD numberRead = 0;
    const auto error = implementation->reading.run (implementation->handle, milliseconds + 100, numberRead, [&] (OVERLAPPED* overlapped)
    {
        return ::ReadFile (implementation->handle, destination, static_cast<DWORD> (maximumSize), nullptr, overlapped);
    });

    if (error == ERROR_SUCCESS || error == ERROR_OPERATION_ABORTED)
        return static_cast<size_t> (numberRead);

    errorMessage = describe ("The serial port stopped working", error);
    return {};
}

bool SerialPort::write (const char* data, size_t size)
{
    if (! isOpen())
        return false;

    // each byte takes up to 12 bits including its start, parity and stop bits, so allow twice that and a second extra
    const auto timeout = 1000 + (static_cast<unsigned long long> (size) * 24 * 1000) / static_cast<unsigned long long> (implementation->baudRate);

    DWORD numberWritten = 0;
    const auto error = implementation->writing.run (implementation->handle, static_cast<DWORD> (timeout), numberWritten, [&] (OVERLAPPED* overlapped)
    {
        return ::WriteFile (implementation->handle, data, static_cast<DWORD> (size), nullptr, overlapped);
    });

    return error == ERROR_SUCCESS && numberWritten == size;
}

std::vector<std::string> SerialPort::getAvailablePorts()
{
    std::vector<std::string> names;
    HKEY key = nullptr;

    // Windows keeps a list of the current ports here. The key doesn't exist if there have never been any.
    if (::RegOpenKeyExA (HKEY_LOCAL_MACHINE, "HARDWARE\\DEVICEMAP\\SERIALCOMM", 0, KEY_READ, &key) != ERROR_SUCCESS)
        return names;

    for (DWORD index = 0;; ++index)
    {
        char device[256] = {}, portName[256] = {};
        DWORD deviceSize = sizeof (device), portNameSize = sizeof (portName) - 1, type = 0;

        const auto result = ::RegEnumValueA (key, index, device, &deviceSize, nullptr, &type, reinterpret_cast<BYTE*> (portName), &portNameSize);

        if (result == ERROR_MORE_DATA)
            continue;

        if (result != ERROR_SUCCESS)
            break;

        if (type == REG_SZ)
            names.emplace_back (portName);
    }

    ::RegCloseKey (key);

    // so that COM10 comes after COM9
    std::sort (names.begin(), names.end(), [] (const std::string& a, const std::string& b)
    {
        return a.size() != b.size() ? a.size() < b.size() : a < b;
    });
    return names;
}

} // namespace osc

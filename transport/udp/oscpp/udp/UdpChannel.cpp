#include "UdpChannel.h"

#include <cstring>
#include <system_error>

namespace osc
{

namespace
{
    // the differences between Windows and everything else
   #ifdef _WIN32
    using SocketLength = int;

    struct WindowsSockets
    {
        WindowsSockets()     { WSADATA data; WSAStartup (MAKEWORD (2, 2), &data); }
        ~WindowsSockets()    { WSACleanup(); }
    };

    void prepareSockets()                                  { static const WindowsSockets sockets; }
    int getLastSocketError()                               { return WSAGetLastError(); }
    void closeSocket (SOCKET handle)                       { closesocket (handle); }
    int pollSocket (WSAPOLLFD& descriptor, int timeout)    { return WSAPoll (&descriptor, 1, timeout); }
    using PollDescriptor = WSAPOLLFD;

    bool makeNonBlocking (SOCKET handle)
    {
        u_long isNonBlocking = 1;
        return ioctlsocket (handle, FIONBIO, &isNonBlocking) == 0;
    }

    bool isWouldBlock (int error)    { return error == WSAEWOULDBLOCK; }

    // Windows reports a reset if nothing was listening for an earlier packet, which isn't a problem for UDP
    bool isHarmless (int error)      { return isWouldBlock (error) || error == WSAECONNRESET || error == WSAENETRESET || error == WSAEINTR; }
   #else
    using SocketLength = socklen_t;

    void prepareSockets() {}
    int getLastSocketError()                            { return errno; }
    void closeSocket (int handle)                       { ::close (handle); }
    int pollSocket (pollfd& descriptor, int timeout)    { return ::poll (&descriptor, 1, timeout); }
    using PollDescriptor = pollfd;

    bool makeNonBlocking (int handle)
    {
        const auto flags = ::fcntl (handle, F_GETFL, 0);
        return flags != -1 && ::fcntl (handle, F_SETFL, flags | O_NONBLOCK) != -1;
    }

    bool isWouldBlock (int error)    { return error == EAGAIN || error == EWOULDBLOCK; }
    bool isHarmless (int error)      { return isWouldBlock (error) || error == EINTR || error == ECONNREFUSED; }
   #endif

    std::string describe (const std::string& problem, int error)
    {
        return problem + ": " + std::system_category().message (error);
    }

    std::optional<sockaddr_in> findAddress (const std::string& host, uint16_t port)
    {
        if (host.empty()) // Windows would use this computer's own address
            return {};

        prepareSockets();

        addrinfo hints {};
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_DGRAM;

        addrinfo* results = nullptr;

        if (::getaddrinfo (host.c_str(), nullptr, &hints, &results) != 0 || results == nullptr)
            return {};

        sockaddr_in address {};
        std::memcpy (&address, results->ai_addr, sizeof (address));
        address.sin_port = htons (port);
        ::freeaddrinfo (results);
        return address;
    }
}

UdpChannel::~UdpChannel()
{
    if (handle != invalidSocket)
        closeSocket (handle);
}

Status UdpChannel::open()
{
    prepareSockets();
    handle = ::socket (AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    if (handle == invalidSocket)
        return Status::failed (describe ("Couldn't create a socket", getLastSocketError()));

    if (! makeNonBlocking (handle))
        return Status::failed (describe ("Couldn't configure the socket", getLastSocketError()));

    // These are only needed for broadcasting and, on macOS, for packets of over 9 KB. Everything else
    // works without them, so it doesn't matter if they fail.
    setOption (SO_BROADCAST, 1);
    setOption (SO_SNDBUF, 65535);
    return Status::ok();
}

Status UdpChannel::bind (uint16_t portToReceiveOn)
{
    sockaddr_in address {};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl (INADDR_ANY);
    address.sin_port = htons (portToReceiveOn);

    if (::bind (handle, reinterpret_cast<const sockaddr*> (&address), sizeof (address)) != 0)
        return Status::failed (describe ("Couldn't receive on UDP port " + std::to_string (portToReceiveOn), getLastSocketError()));

    SocketLength length = sizeof (address);

    if (::getsockname (handle, reinterpret_cast<sockaddr*> (&address), &length) == 0)
        localPort = ntohs (address.sin_port);

    buffer.resize (65536);
    return Status::ok();
}

Status UdpChannel::setRemote (const std::string& host, uint16_t port)
{
    const auto address = findAddress (host, port);

    if (! address)
        return Status::failed ("Couldn't find the host: " + host);

    const std::lock_guard<std::mutex> lock (remoteLock);
    remote = address;
    return Status::ok();
}

bool UdpChannel::receive (std::chrono::milliseconds timeout, const PacketHandler& handler, std::string& errorMessage)
{
    if (! waitUntil (POLLIN, timeout))
        return true;

    const auto size = ::recvfrom (handle, buffer.data(), static_cast<SocketLength> (buffer.size()), 0, nullptr, nullptr);

    if (size >= 0)
    {
        handler (buffer.data(), static_cast<size_t> (size));
        return true;
    }

    const auto error = getLastSocketError();

    if (isHarmless (error))
        return true;

    errorMessage = describe ("Couldn't receive from UDP port " + std::to_string (localPort), error);
    return false;
}

bool UdpChannel::send (const char* data, size_t size)
{
    std::optional<sockaddr_in> destination;

    {
        const std::lock_guard<std::mutex> lock (remoteLock);
        destination = remote;
    }

    if (! destination)
        return false;

    if (sendTo (*destination, data, size))
        return true;

    // if the system's buffer is full then give it a chance to empty
    return isWouldBlock (getLastSocketError())
           && waitUntil (POLLOUT, std::chrono::milliseconds (100))
           && sendTo (*destination, data, size);
}

bool UdpChannel::sendTo (const sockaddr_in& destination, const char* data, size_t size)
{
    const auto numberSent = ::sendto (handle, data, static_cast<SocketLength> (size), 0,
                                      reinterpret_cast<const sockaddr*> (&destination), sizeof (destination));
    return numberSent >= 0 && static_cast<size_t> (numberSent) == size;
}

bool UdpChannel::waitUntil (short event, std::chrono::milliseconds timeout)
{
    PollDescriptor descriptor {};
    descriptor.fd = handle;
    descriptor.events = event;
    return pollSocket (descriptor, static_cast<int> (timeout.count())) > 0;
}

void UdpChannel::setOption (int option, int value)
{
    ::setsockopt (handle, SOL_SOCKET, option, reinterpret_cast<const char*> (&value), sizeof (value));
}

} // namespace osc

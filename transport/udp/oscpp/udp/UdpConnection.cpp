#include "UdpConnection.h"

#ifdef _WIN32
 #ifndef NOMINMAX
  #define NOMINMAX
 #endif
 #include <winsock2.h>
 #include <ws2tcpip.h>
#else
 #include <arpa/inet.h>
 #include <cerrno>
 #include <fcntl.h>
 #include <netdb.h>
 #include <netinet/in.h>
 #include <poll.h>
 #include <sys/socket.h>
 #include <unistd.h>
#endif

#include <cstring>
#include <optional>
#include <system_error>

namespace osc
{

namespace
{
    // the differences between Windows and everything else
   #ifdef _WIN32
    using SocketHandle = SOCKET;
    using SocketLength = int;
    constexpr SocketHandle invalidSocket = INVALID_SOCKET;

    struct WindowsSockets
    {
        WindowsSockets()     { WSADATA data; WSAStartup (MAKEWORD (2, 2), &data); }
        ~WindowsSockets()    { WSACleanup(); }
    };

    void prepareSockets()                                  { static const WindowsSockets sockets; }
    int getLastSocketError()                               { return WSAGetLastError(); }
    void closeSocket (SocketHandle handle)                 { closesocket (handle); }
    int pollSocket (WSAPOLLFD& descriptor, int timeout)    { return WSAPoll (&descriptor, 1, timeout); }
    using PollDescriptor = WSAPOLLFD;

    bool makeNonBlocking (SocketHandle handle)
    {
        u_long isNonBlocking = 1;
        return ioctlsocket (handle, FIONBIO, &isNonBlocking) == 0;
    }

    bool isWouldBlock (int error)    { return error == WSAEWOULDBLOCK; }

    // Windows reports a reset if nothing was listening for an earlier packet, which isn't a problem for UDP
    bool isHarmless (int error)      { return isWouldBlock (error) || error == WSAECONNRESET || error == WSAENETRESET || error == WSAEINTR; }
   #else
    using SocketHandle = int;
    using SocketLength = socklen_t;
    constexpr SocketHandle invalidSocket = -1;

    void prepareSockets() {}
    int getLastSocketError()                            { return errno; }
    void closeSocket (SocketHandle handle)              { ::close (handle); }
    int pollSocket (pollfd& descriptor, int timeout)    { return ::poll (&descriptor, 1, timeout); }
    using PollDescriptor = pollfd;

    bool makeNonBlocking (SocketHandle handle)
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

    class UdpChannel : public Channel
    {
    public:
        UdpChannel() : buffer (65536) {}

        ~UdpChannel() override
        {
            if (handle != invalidSocket)
                closeSocket (handle);
        }

        Status open (uint16_t portToReceiveOn)
        {
            prepareSockets();
            handle = ::socket (AF_INET, SOCK_DGRAM, IPPROTO_UDP);

            if (handle == invalidSocket)
                return Status::failed (describe ("Couldn't create a socket", getLastSocketError()));

            if (! makeNonBlocking (handle))
                return Status::failed (describe ("Couldn't configure the socket", getLastSocketError()));

            // These are only needed for broadcasting and, on macOS, for packets of over 9 KB. Everything
            // else works without them, so it doesn't matter if they fail.
            setOption (SO_BROADCAST, 1);
            setOption (SO_SNDBUF, 65535);

            sockaddr_in address {};
            address.sin_family = AF_INET;
            address.sin_addr.s_addr = htonl (INADDR_ANY);
            address.sin_port = htons (portToReceiveOn);

            if (::bind (handle, reinterpret_cast<const sockaddr*> (&address), sizeof (address)) != 0)
                return Status::failed (describe ("Couldn't receive on UDP port " + std::to_string (portToReceiveOn), getLastSocketError()));

            SocketLength length = sizeof (address);

            if (::getsockname (handle, reinterpret_cast<sockaddr*> (&address), &length) == 0)
                localPort = ntohs (address.sin_port);

            return Status::ok();
        }

        void setRemote (std::optional<sockaddr_in> newRemote)
        {
            const std::lock_guard<std::mutex> lock (remoteLock);
            remote = newRemote;
        }

        uint16_t getLocalPort() const noexcept    { return localPort; }

        bool receive (std::chrono::milliseconds timeout, const PacketHandler& handler, std::string& errorMessage) override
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

        bool send (const char* data, size_t size) override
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

    private:
        bool sendTo (const sockaddr_in& destination, const char* data, size_t size)
        {
            const auto numberSent = ::sendto (handle, data, static_cast<SocketLength> (size), 0,
                                              reinterpret_cast<const sockaddr*> (&destination), sizeof (destination));
            return numberSent >= 0 && static_cast<size_t> (numberSent) == size;
        }

        /** Returns true if the socket is ready, or if it has an error to be read. */
        bool waitUntil (short event, std::chrono::milliseconds timeout)
        {
            PollDescriptor descriptor {};
            descriptor.fd = handle;
            descriptor.events = event;
            return pollSocket (descriptor, static_cast<int> (timeout.count())) > 0;
        }

        void setOption (int option, int value)
        {
            ::setsockopt (handle, SOL_SOCKET, option, reinterpret_cast<const char*> (&value), sizeof (value));
        }

        SocketHandle handle = invalidSocket;
        uint16_t localPort = 0;
        std::vector<char> buffer; // only used by the receive thread

        std::mutex remoteLock;
        std::optional<sockaddr_in> remote;
    };
}

UdpConnection::~UdpConnection()
{
    disconnect(); // while this is still a UdpConnection, as listeners might be using it
}

Status UdpConnection::connect (const Settings& settings)
{
    if (isReceiveThread()) // check this first, as disconnecting would stop the connection
        return Status::failed ("A connection can't be connected from its own receive thread");

    disconnect(); // so that the same local port can be used again

    std::optional<sockaddr_in> remote;

    if (! settings.remoteHost.empty())
    {
        remote = findAddress (settings.remoteHost, settings.remotePort);

        if (! remote)
            return Status::failed ("Couldn't find the host: " + settings.remoteHost);
    }

    auto newChannel = std::make_shared<UdpChannel>();

    if (auto status = newChannel->open (settings.localPort); ! status)
        return status;

    newChannel->setRemote (remote);
    return start (newChannel);
}

Status UdpConnection::setRemote (const std::string& host, uint16_t port)
{
    const auto address = findAddress (host, port);

    if (! address)
        return Status::failed ("Couldn't find the host: " + host);

    const auto channel = std::static_pointer_cast<UdpChannel> (getChannel());

    if (channel == nullptr)
        return Status::failed ("Not connected");

    channel->setRemote (address);
    return Status::ok();
}

uint16_t UdpConnection::getLocalPort() const
{
    const auto channel = std::static_pointer_cast<UdpChannel> (getChannel());
    return channel != nullptr ? channel->getLocalPort() : uint16_t { 0 };
}

} // namespace osc

#pragma once

// This is internal to oscpp::udp. It isn't included by the public headers, as it includes the system's
// networking headers.

#include <oscpp/connection/Connection.h>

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

#include <cstdint>
#include <optional>

namespace osc
{

/** A UDP socket. */
class UdpChannel : public Channel
{
public:
    UdpChannel() = default;
    ~UdpChannel() override;

    /** Creates a socket for sending. Only call this once. */
    Status open();

    /** Starts receiving on a port, or on any free one if this is 0. */
    Status bind (uint16_t portToReceiveOn);

    /** Sets where to send to. This can be changed at any time. */
    Status setRemote (const std::string& host, uint16_t port);

    /** The port being used to receive, or 0 if bind() hasn't been called. */
    uint16_t getLocalPort() const noexcept    { return localPort; }

    bool receive (std::chrono::milliseconds timeout, const PacketHandler& handler, std::string& errorMessage) override;
    bool send (const char* data, size_t size) override;

private:
   #ifdef _WIN32
    using SocketHandle = SOCKET;
    static constexpr SocketHandle invalidSocket = INVALID_SOCKET;
   #else
    using SocketHandle = int;
    static constexpr SocketHandle invalidSocket = -1;
   #endif

    bool sendTo (const sockaddr_in& destination, const char* data, size_t size);

    /** Returns true if the socket is ready, or if it has an error to be read. */
    bool waitUntil (short event, std::chrono::milliseconds timeout);

    void setOption (int option, int value);

    SocketHandle handle = invalidSocket;
    uint16_t localPort = 0;
    std::vector<char> buffer; // only used by the receive thread

    std::mutex remoteLock;
    std::optional<sockaddr_in> remote;
};

} // namespace osc

#pragma once

#include <oscpp/connection/Connection.h>

#include <cstdint>
#include <string>

namespace osc
{

/**
 * Sends and receives OSC over UDP, using IPv4.
 *
 * One socket is used for both directions, so other programs can reply to the port that a message came
 * from. To only send, use UdpSender instead, which doesn't need a thread.
 *
 * @code
 * osc::UdpConnection connection;
 * connection.addListener (listener);
 *
 * // send to port 8000 on this computer, and receive on port 9000
 * if (const auto status = connection.connect ({ "127.0.0.1", 8000, 9000 }))
 *     connection.send (osc::Message ("/hello", 1));
 * else
 *     std::cerr << status.getErrorMessage();
 * @endcode
 */
class UdpConnection : public Connection
{
public:
    struct Settings
    {
        /** The name or IP address to send to. This can be a broadcast address, or empty to only receive. */
        std::string remoteHost;
        uint16_t remotePort = 0;

        /** The port to receive on, or 0 to use any that is free. */
        uint16_t localPort = 0;
    };

    /** Returns the settings for receiving on a port without being able to send. */
    static Settings receiveOnly (uint16_t localPort)    { return { {}, 0, localPort }; }

    UdpConnection() = default;
    ~UdpConnection() override;

    /** Closes any existing connection and opens a new one. This can take a while if the host name has to
        be looked up. */
    Status connect (const Settings& settings);

    /** Changes where to send to without reconnecting. */
    Status setRemote (const std::string& host, uint16_t port);

    /** The port being used to receive, or 0 if this isn't connected. */
    uint16_t getLocalPort() const;
};

} // namespace osc

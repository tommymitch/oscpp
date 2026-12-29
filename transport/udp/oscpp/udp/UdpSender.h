#pragma once

#include <oscpp/connection/Connection.h>

#include <cstdint>
#include <memory>
#include <mutex>
#include <string>

namespace osc
{

class UdpChannel;

/**
 * Sends OSC over UDP, using IPv4. This can't receive anything, so unlike UdpConnection it has no thread.
 *
 * It can be used by several threads at once, but it isn't real-time safe, so don't send from an audio
 * thread.
 *
 * @code
 * osc::UdpSender sender;
 *
 * if (const auto status = sender.connect ("127.0.0.1", 8000))
 *     sender.send (osc::Message ("/hello", 1));
 * else
 *     std::cerr << status.getErrorMessage();
 * @endcode
 */
class UdpSender
{
public:
    UdpSender() = default;

    UdpSender (const UdpSender&) = delete;
    UdpSender& operator= (const UdpSender&) = delete;

    /** Sets where to send to: the name or IP address of a host, which can be a broadcast address, and a
        port. If this fails then nothing can be sent until it is called again successfully. This can take
        a while if the host name has to be looked up. */
    Status connect (const std::string& host, uint16_t port);

    void disconnect();
    bool isConnected() const;

    /** Sends straight away. Returns false if this isn't connected or the content couldn't be sent.
        Returning true doesn't mean that anything received it. */
    bool send (const Message& message)    { return sendEncoded (message.encode()); }
    bool send (const Bundle& bundle)      { return sendEncoded (bundle.encode()); }
    bool send (const Packet& packet)      { return sendEncoded (packet.encode()); }

private:
    std::shared_ptr<UdpChannel> getChannel() const;
    void setChannel (std::shared_ptr<UdpChannel> newChannel);
    bool sendEncoded (const std::vector<char>& data);

    mutable std::mutex channelLock;
    std::shared_ptr<UdpChannel> channel;
};

} // namespace osc

#include "UdpConnection.h"
#include "UdpChannel.h"

namespace osc
{

UdpConnection::~UdpConnection()
{
    disconnect(); // while this is still a UdpConnection, as listeners might be using it
}

Status UdpConnection::connect (const Settings& settings)
{
    if (isReceiveThread()) // check this first, as disconnecting would stop the connection
        return Status::failed ("A connection can't be connected from its own receive thread");

    disconnect(); // so that the same local port can be used again

    const auto newChannel = std::make_shared<UdpChannel>();

    if (auto status = newChannel->open(); ! status)
        return status;

    if (! settings.remoteHost.empty())
        if (auto status = newChannel->setRemote (settings.remoteHost, settings.remotePort); ! status)
            return status;

    if (auto status = newChannel->bind (settings.localPort); ! status)
        return status;

    return start (newChannel);
}

Status UdpConnection::setRemote (const std::string& host, uint16_t port)
{
    const auto channel = std::static_pointer_cast<UdpChannel> (getChannel());
    return channel != nullptr ? channel->setRemote (host, port) : Status::failed ("Not connected");
}

uint16_t UdpConnection::getLocalPort() const
{
    const auto channel = std::static_pointer_cast<UdpChannel> (getChannel());
    return channel != nullptr ? channel->getLocalPort() : uint16_t { 0 };
}

} // namespace osc

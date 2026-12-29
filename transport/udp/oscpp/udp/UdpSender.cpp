#include "UdpSender.h"
#include "UdpChannel.h"

namespace osc
{

Status UdpSender::connect (const std::string& host, uint16_t port)
{
    disconnect();

    auto newChannel = std::make_shared<UdpChannel>();

    if (auto status = newChannel->open(); ! status)
        return status;

    if (auto status = newChannel->setRemote (host, port); ! status)
        return status;

    setChannel (std::move (newChannel));
    return Status::ok();
}

void UdpSender::disconnect()
{
    setChannel (nullptr);
}

bool UdpSender::isConnected() const
{
    return getChannel() != nullptr;
}

bool UdpSender::sendEncoded (const std::vector<char>& data)
{
    const auto channelToUse = getChannel();
    return channelToUse != nullptr && ! data.empty() && channelToUse->send (data.data(), data.size());
}

std::shared_ptr<UdpChannel> UdpSender::getChannel() const
{
    const std::lock_guard<std::mutex> lock (channelLock);
    return channel;
}

void UdpSender::setChannel (std::shared_ptr<UdpChannel> newChannel)
{
    const std::lock_guard<std::mutex> lock (channelLock);
    channel = std::move (newChannel);
}

} // namespace osc

#include "Connection.h"

#include <algorithm>

namespace osc
{

namespace
{
    // the longest that disconnecting has to wait for the receive thread to notice
    constexpr std::chrono::milliseconds receiveTimeout { 20 };
}

Connection::~Connection()
{
    disconnect();
}

Status Connection::start (std::shared_ptr<Channel> newChannel)
{
    if (isReceiveThread())
        return Status::failed ("A connection can't be connected from its own receive thread");

    const std::lock_guard<std::mutex> lock (startStopLock);
    stop();

    {
        const std::lock_guard<std::mutex> lockChannel (channelLock);
        channel = newChannel;
    }

    shouldStop = false;
    connected = true;
    thread = std::thread ([this, newChannel]() mutable { run (std::move (newChannel)); });
    return Status::ok();
}

void Connection::disconnect()
{
    if (isReceiveThread())
    {
        // the thread can't wait for itself, so it finishes off when the listener returns
        connected = false;
        shouldStop = true;
        return;
    }

    const std::lock_guard<std::mutex> lock (startStopLock);
    stop();
}

void Connection::stop()
{
    if (! thread.joinable())
        return;

    shouldStop = true;
    thread.join();
}

void Connection::run (std::shared_ptr<Channel> channelToUse)
{
    receiveThreadId = std::this_thread::get_id();
    callListeners ([] (Listener& listener) { listener.connectionChanged (true, {}); });

    const Channel::PacketHandler handler = [this] (const char* data, size_t size)
    {
        if (! shouldStop)
            handlePacket (data, size);
    };

    std::string errorMessage;

    while (! shouldStop)
        if (! channelToUse->receive (receiveTimeout, handler, errorMessage))
            break;

    connected = false;

    {
        const std::lock_guard<std::mutex> lock (channelLock);
        channel.reset();
    }

    channelToUse.reset(); // closes it, unless another thread is in the middle of sending

    callListeners ([&] (Listener& listener) { listener.connectionChanged (false, errorMessage); });
    receiveThreadId = std::thread::id();
}

void Connection::handlePacket (const char* data, size_t size)
{
    const auto packet = Packet::decode (data, size);

    if (! packet)
    {
        callListeners ([&] (Listener& listener) { listener.invalidPacketReceived (packet.getError()); });
        return;
    }

    packet->forEachMessage ([this] (const Message& message, TimeTag timeTag)
    {
        if (! shouldStop) // a listener might disconnect part of the way through a bundle
            callListeners ([&] (Listener& listener) { listener.messageReceived (message, timeTag); });
    });
}

bool Connection::sendEncoded (const std::vector<char>& data)
{
    if (data.empty() || ! connected)
        return false;

    const auto channelToUse = getChannel();
    return channelToUse != nullptr && channelToUse->send (data.data(), data.size());
}

std::shared_ptr<Channel> Connection::getChannel() const
{
    const std::lock_guard<std::mutex> lock (channelLock);
    return channel;
}

void Connection::addListener (Listener& listener)
{
    const std::lock_guard<std::recursive_mutex> lock (listenersLock);

    if (std::find (listeners.begin(), listeners.end(), &listener) == listeners.end())
        listeners.push_back (&listener);
}

void Connection::removeListener (Listener& listener)
{
    const std::lock_guard<std::recursive_mutex> lock (listenersLock);
    listeners.erase (std::remove (listeners.begin(), listeners.end(), &listener), listeners.end());
}

template <typename Callback>
void Connection::callListeners (Callback&& callback)
{
    const std::lock_guard<std::recursive_mutex> lock (listenersLock);

    // listeners can be added and removed by the ones being called, so use a copy and check each one
    const auto listenersToCall = listeners;

    for (auto* listener : listenersToCall)
        if (std::find (listeners.begin(), listeners.end(), listener) != listeners.end())
            callback (*listener);
}

} // namespace osc

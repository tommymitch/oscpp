#pragma once

#include <oscpp/Bundle.h>
#include <oscpp/Message.h>

#include <atomic>
#include <chrono>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace osc
{

/** Whether an attempt to connect worked and, if it didn't, a description of what went wrong. */
class [[nodiscard]] Status
{
public:
    static Status ok()                               { return {}; }
    static Status failed (std::string message)       { Status s; s.succeeded = false; s.errorMessage = std::move (message); return s; }

    bool wasOk() const noexcept                      { return succeeded; }
    explicit operator bool() const noexcept          { return succeeded; }
    const std::string& getErrorMessage() const noexcept    { return errorMessage; }

private:
    bool succeeded = true;
    std::string errorMessage;
};

/**
 * Something that sends and receives whole OSC packets, such as a socket. Implement this to add a new
 * type of connection, and derive a class from Connection that passes it to start().
 *
 * receive() is only called by the connection's receive thread. send() can be called by any thread,
 * including several at once and at the same time as receive().
 */
class Channel
{
public:
    using PacketHandler = std::function<void (const char* data, size_t size)>;

    virtual ~Channel() = default;

    /** Waits for up to the timeout, and calls the handler for each packet received. Returns false, and
        sets the error message, if the connection has been lost. Receiving nothing isn't an error. */
    virtual bool receive (std::chrono::milliseconds timeout, const PacketHandler& handler, std::string& errorMessage) = 0;

    /** Sends one packet. Returns false if it couldn't be sent. */
    virtual bool send (const char* data, size_t size) = 0;
};

/**
 * The base class of every type of connection.
 *
 * All of the listener functions are called on the connection's own receive thread, so protect any data
 * that they share with other threads. It is safe to use the connection from inside them: to send, to
 * add or remove listeners, or to disconnect. The exceptions are that a connection can't be connected or
 * destroyed from its own receive thread.
 *
 * Don't hold a lock that a listener also needs when calling disconnect(), removeListener() or a connect
 * function, as these can wait for a listener that is currently being called to finish.
 *
 * Nothing here is real-time safe, so don't send from an audio thread.
 */
class Connection
{
public:
    class Listener
    {
    public:
        virtual ~Listener() = default;

        /** Called for each message, including each one in a bundle. The time tag is that of the bundle
            that contains it, or TimeTag::immediately() if it wasn't in one. Bundles are not held back
            until their time arrives. */
        virtual void messageReceived (const Message& message, TimeTag timeTag) = 0;

        /** Called after connecting and disconnecting. The error message is empty unless the connection
            was lost because of an error. */
        virtual void connectionChanged (bool /*isConnected*/, const std::string& /*errorMessage*/) {}

        /** Called when something arrives that isn't valid OSC. */
        virtual void invalidPacketReceived (Error /*error*/) {}
    };

    virtual ~Connection();

    Connection (const Connection&) = delete;
    Connection& operator= (const Connection&) = delete;

    bool isConnected() const noexcept    { return connected; }

    /** Closes the connection. When this returns, listeners won't be called again until the next time it
        is connected. The exception is when it's called by a listener: the connection then closes, and
        connectionChanged() is called, after that listener returns. */
    void disconnect();

    /** Sends straight away. Returns false if this isn't connected or the content couldn't be sent. For
        UDP, true doesn't mean that anything received it. */
    bool send (const Message& message)    { return sendEncoded (message.encode()); }
    bool send (const Bundle& bundle)      { return sendEncoded (bundle.encode()); }
    bool send (const Packet& packet)      { return sendEncoded (packet.encode()); }

    /** Adds a listener, which must be removed before it is destroyed. */
    void addListener (Listener& listener);

    /** Removes a listener. It won't be called again after this returns, or after it returns itself if
        it is what called this. */
    void removeListener (Listener& listener);

protected:
    Connection() = default;

    /** Closes any existing connection, then starts using this channel. */
    Status start (std::shared_ptr<Channel> newChannel);

    /** The channel in use, or nullptr if there isn't one. */
    std::shared_ptr<Channel> getChannel() const;

    bool isReceiveThread() const noexcept    { return std::this_thread::get_id() == receiveThreadId; }

private:
    void stop();
    void run (std::shared_ptr<Channel> channelToUse);
    void handlePacket (const char* data, size_t size);
    bool sendEncoded (const std::vector<char>& data);

    template <typename Callback>
    void callListeners (Callback&& callback);

    std::mutex startStopLock;                  // held while starting or stopping the thread
    std::thread thread;
    std::atomic<std::thread::id> receiveThreadId {};
    std::atomic<bool> shouldStop { false };
    std::atomic<bool> connected { false };

    mutable std::mutex channelLock;            // only held briefly, never while calling anything else
    std::shared_ptr<Channel> channel;

    std::recursive_mutex listenersLock;        // held while calling listeners, so that removing one waits
    std::vector<Listener*> listeners;
};

} // namespace osc

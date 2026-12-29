#pragma once

#include "TestHelpers.h"

#include <oscpp/connection/Connection.h>

#include <condition_variable>

/** Records everything that it's told, and lets a test wait for something to happen. */
class RecordingListener : public osc::Connection::Listener
{
public:
    std::function<void (const osc::Message&)> onMessage; // set this before connecting

    void messageReceived (const osc::Message& message, osc::TimeTag timeTag) override
    {
        if (onMessage)
            onMessage (message);
        record (message.toString() + (timeTag.isImmediately() ? "" : " @" + std::to_string (timeTag.value)));
    }

    void connectionChanged (bool isConnected, const std::string& errorMessage) override
    {
        record ((isConnected ? "connected" : "disconnected") + (errorMessage.empty() ? "" : ": " + errorMessage));
    }

    void invalidPacketReceived (osc::Error) override    { record ("invalid"); }

    std::vector<std::string> getEvents() const
    {
        const std::lock_guard<std::mutex> lock (mutex);
        return events;
    }

    /** Returns false if there still aren't this many events after a few seconds. */
    bool waitForEvents (size_t number)
    {
        std::unique_lock<std::mutex> lock (mutex);
        return changed.wait_for (lock, std::chrono::seconds (5), [&] { return events.size() >= number; });
    }

private:
    void record (std::string event)
    {
        const std::lock_guard<std::mutex> lock (mutex);
        events.push_back (std::move (event));
        changed.notify_all();
    }

    mutable std::mutex mutex;
    std::condition_variable changed;
    std::vector<std::string> events;
};

using Events = std::vector<std::string>;

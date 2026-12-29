#include "ConnectionTestHelpers.h"

namespace
{
    /** Receives whatever packets the test gives it. */
    class FakeChannel : public osc::Channel
    {
    public:
        bool receive (std::chrono::milliseconds timeout, const PacketHandler& handler, std::string& errorMessage) override
        {
            std::vector<char> packet;
            {
                std::unique_lock<std::mutex> lock (mutex);
                if (! changed.wait_for (lock, timeout, [this] { return ! packets.empty() || ! error.empty(); }))
                    return true;

                if (packets.empty())
                {
                    errorMessage = error;
                    return false;
                }
                packet = packets.front();
                packets.erase (packets.begin());
            }
            handler (packet.data(), packet.size());
            return true;
        }

        bool send (const char* data, size_t size) override
        {
            push ({ data, data + size }); // everything sent is received again
            return true;
        }

        void push (std::vector<char> packet)
        {
            const std::lock_guard<std::mutex> lock (mutex);
            packets.push_back (std::move (packet));
            changed.notify_all();
        }

        void fail (std::string message)
        {
            const std::lock_guard<std::mutex> lock (mutex);
            error = std::move (message);
            changed.notify_all();
        }

    private:
        std::mutex mutex;
        std::condition_variable changed;
        std::vector<std::vector<char>> packets;
        std::string error;
    };

    class FakeConnection : public osc::Connection
    {
    public:
        ~FakeConnection() override    { disconnect(); }

        osc::Status connect()
        {
            auto newChannel = std::make_shared<FakeChannel>();
            auto status = start (newChannel);
            if (status)
                fake = newChannel;
            return status;
        }

        std::shared_ptr<FakeChannel> fake;
    };
}

TEST_SUITE ("Connection")
{
    TEST_CASE ("Listeners are told about messages, bundles, invalid packets and disconnecting")
    {
        RecordingListener listener;
        FakeConnection connection;
        connection.addListener (listener);
        CHECK_FALSE (connection.isConnected());
        CHECK_FALSE (connection.send (osc::Message ("/a")));

        REQUIRE (connection.connect());
        CHECK (connection.isConnected());
        CHECK (connection.send (osc::Message ("/a", 1)));

        osc::Bundle bundle (osc::TimeTag (50));
        bundle.add (osc::Message ("/b"));
        bundle.add (osc::Message ("/c"));
        CHECK (connection.send (bundle));

        connection.fake->push ({});
        connection.fake->push ({ 'j', 'u', 'n', 'k' });
        CHECK_FALSE (connection.send (osc::Message())); // no address

        REQUIRE (listener.waitForEvents (6));
        connection.disconnect();
        CHECK_FALSE (connection.isConnected());
        CHECK (listener.getEvents() == Events { "connected", "/a 1", "/b @50", "/c @50", "invalid", "invalid", "disconnected" });
    }

    TEST_CASE ("Listeners are told if the connection is lost, and it can be connected again")
    {
        RecordingListener listener;
        FakeConnection connection;
        connection.addListener (listener);
        REQUIRE (connection.connect());
        connection.fake->fail ("unplugged");
        REQUIRE (listener.waitForEvents (2));
        CHECK_FALSE (connection.isConnected());
        CHECK_FALSE (connection.send (osc::Message ("/a")));

        REQUIRE (connection.connect());
        CHECK (connection.send (osc::Message ("/b")));
        REQUIRE (listener.waitForEvents (4));
        CHECK (listener.getEvents() == Events { "connected", "disconnected: unplugged", "connected", "/b" });
    }

    TEST_CASE ("Listeners can send")
    {
        RecordingListener listener;
        FakeConnection connection;
        listener.onMessage = [&] (const osc::Message& message)
        {
            if (message.matches ("/ping"))
                connection.send (osc::Message ("/pong"));
        };
        connection.addListener (listener);
        REQUIRE (connection.connect());
        connection.send (osc::Message ("/ping"));
        REQUIRE (listener.waitForEvents (3));
        CHECK (listener.getEvents() == Events { "connected", "/ping", "/pong" });
    }

    TEST_CASE ("Listeners can disconnect, but not connect")
    {
        RecordingListener listener;
        FakeConnection connection;
        bool didConnect = true;
        listener.onMessage = [&] (const osc::Message&)
        {
            didConnect = connection.connect().wasOk();
            connection.disconnect();
        };
        connection.addListener (listener);
        REQUIRE (connection.connect());

        osc::Bundle bundle;
        bundle.add (osc::Message ("/a"));
        bundle.add (osc::Message ("/never"));
        connection.send (bundle);

        REQUIRE (listener.waitForEvents (3));
        connection.disconnect(); // does nothing, but waits for the thread to finish
        CHECK_FALSE (didConnect);
        CHECK (listener.getEvents() == Events { "connected", "/a", "disconnected" });
    }

    TEST_CASE ("Listeners can add and remove listeners, including themselves")
    {
        RecordingListener first, second, third;
        FakeConnection connection;
        first.onMessage = [&] (const osc::Message&)
        {
            connection.removeListener (first);
            connection.removeListener (second);
            connection.addListener (third);
        };
        connection.addListener (first);
        connection.addListener (first); // adding it twice makes no difference
        connection.addListener (second);
        REQUIRE (connection.connect());
        connection.send (osc::Message ("/a"));
        connection.send (osc::Message ("/b"));
        REQUIRE (third.waitForEvents (1));
        connection.disconnect();
        CHECK (first.getEvents() == Events { "connected", "/a" });
        CHECK (second.getEvents() == Events { "connected" });
        CHECK (third.getEvents() == Events { "/b", "disconnected" });
    }

    TEST_CASE ("Can be used from several threads at once")
    {
        RecordingListener listener;
        FakeConnection connection;
        connection.addListener (listener);
        REQUIRE (connection.connect());

        std::vector<std::thread> threads;
        for (int i = 0; i < 4; ++i)
            threads.emplace_back ([&]
            {
                RecordingListener temporary;
                for (int n = 0; n < 100; ++n)
                {
                    connection.addListener (temporary);
                    connection.send (osc::Message ("/a"));
                    connection.removeListener (temporary);
                }
            });

        for (auto& thread : threads)
            thread.join();

        CHECK (listener.waitForEvents (401));

        std::thread other ([&] { connection.disconnect(); });
        connection.disconnect();
        other.join();
        CHECK (listener.getEvents().size() == 402);
    }
}

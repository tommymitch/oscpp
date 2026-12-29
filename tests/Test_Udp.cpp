#include "ConnectionTestHelpers.h"

#include <oscpp/udp/UdpConnection.h>

TEST_SUITE ("Udp")
{
    TEST_CASE ("Messages can be sent both ways")
    {
        RecordingListener clientListener, serverListener;
        osc::UdpConnection client, server;
        client.addListener (clientListener);
        server.addListener (serverListener);

        REQUIRE (server.connect ({}));
        CHECK (server.getLocalPort() != 0);
        REQUIRE (client.connect ({ "127.0.0.1", server.getLocalPort() }));
        REQUIRE (server.setRemote ("localhost", client.getLocalPort()));

        CHECK (client.send (osc::Message ("/hello", 1, "two")));
        REQUIRE (serverListener.waitForEvents (2));
        CHECK (server.send (osc::Message ("/reply", 3.0f)));
        REQUIRE (clientListener.waitForEvents (2));

        client.disconnect();
        server.disconnect();
        CHECK (client.getLocalPort() == 0);
        CHECK (serverListener.getEvents() == Events { "connected", "/hello 1 two", "disconnected" });
        CHECK (clientListener.getEvents() == Events { "connected", "/reply 3.000000", "disconnected" });
    }

    TEST_CASE ("Large packets can be sent, but not ones that are too big for UDP")
    {
        size_t sizeReceived = 0;
        RecordingListener listener;
        listener.onMessage = [&] (const osc::Message& message) { sizeReceived = message[0].getBlob().size(); };

        osc::UdpConnection connection;
        connection.addListener (listener);
        REQUIRE (connection.connect ({}));
        REQUIRE (connection.setRemote ("127.0.0.1", connection.getLocalPort()));

        CHECK (connection.send (osc::Message ("/blob", osc::Blob (60000))));
        REQUIRE (listener.waitForEvents (2));
        connection.disconnect();
        CHECK (sizeReceived == 60000);

        REQUIRE (connection.connect ({ "127.0.0.1", 9 }));
        CHECK_FALSE (connection.send (osc::Message ("/blob", osc::Blob (70000))));
    }

    TEST_CASE ("Problems with connecting are reported")
    {
        osc::UdpConnection first, second;
        REQUIRE (first.connect ({}));

        const auto portInUse = second.connect ({ "127.0.0.1", 9, first.getLocalPort() });
        CHECK_FALSE (portInUse);
        CHECK (portInUse.getErrorMessage().find (std::to_string (first.getLocalPort())) != std::string::npos);
        CHECK_FALSE (second.isConnected());

        CHECK_FALSE (second.connect ({ "not a host", 9 }));
        CHECK_FALSE (second.setRemote ("127.0.0.1", 9)); // not connected
        CHECK_FALSE (first.send (osc::Message ("/a")));  // nowhere to send to
    }

    TEST_CASE ("The same port can be used again after disconnecting")
    {
        RecordingListener listener;
        osc::UdpConnection connection;
        connection.addListener (listener);
        REQUIRE (connection.connect ({}));
        const auto port = connection.getLocalPort();

        for (int i = 0; i < 5; ++i)
            REQUIRE (connection.connect ({ "127.0.0.1", port, port })); // replaces the existing connection

        CHECK (connection.send (osc::Message ("/a")));
        REQUIRE (listener.waitForEvents (12));
        CHECK (listener.getEvents().back() == "/a");
    }

    TEST_CASE ("Sending to a port that nothing is using doesn't close the connection")
    {
        RecordingListener listener;
        osc::UdpConnection unused, connection;
        REQUIRE (unused.connect ({}));
        const auto unusedPort = unused.getLocalPort();
        unused.disconnect();

        connection.addListener (listener);
        REQUIRE (connection.connect ({ "127.0.0.1", unusedPort }));
        for (int i = 0; i < 5; ++i)
            connection.send (osc::Message ("/a"));

        REQUIRE (connection.setRemote ("127.0.0.1", connection.getLocalPort()));
        CHECK (connection.send (osc::Message ("/b")));
        REQUIRE (listener.waitForEvents (2));
        CHECK (listener.getEvents() == Events { "connected", "/b" });
    }
}

#include "ConnectionTestHelpers.h"

#include <oscpp/serial/SerialConnection.h>
#include <oscpp/slip/Slip.h>

#ifndef _WIN32
 #include <cstdlib>
 #include <fcntl.h>
 #include <sys/select.h>
 #include <unistd.h>

namespace
{
    /** A pretend device. Its port behaves like a real serial port that is plugged into this. */
    class FakeDevice
    {
    public:
        FakeDevice() : descriptor (::posix_openpt (O_RDWR | O_NOCTTY))
        {
            REQUIRE (descriptor != -1);
            REQUIRE (::grantpt (descriptor) == 0);
            REQUIRE (::unlockpt (descriptor) == 0);
            REQUIRE (::fcntl (descriptor, F_SETFL, O_NONBLOCK) != -1);
            portName = ::ptsname (descriptor);
        }

        ~FakeDevice()    { unplug(); }

        void unplug()
        {
            if (descriptor != -1)
                ::close (descriptor);
            descriptor = -1;
        }

        /** Sends everything, reading at the same time if needed. */
        void send (const std::vector<char>& data)
        {
            size_t position = 0;
            const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds (10);
            while (position < data.size())
            {
                REQUIRE (std::chrono::steady_clock::now() < deadline);
                const auto written = ::write (descriptor, data.data() + position, data.size() - position);
                if (written > 0)
                    position += static_cast<size_t> (written);
                else
                    std::this_thread::sleep_for (std::chrono::milliseconds (1));
            }
        }

        void send (const osc::Message& message)
        {
            const auto packet = message.encode();
            send (osc::slip::encode (packet.data(), packet.size()));
        }

        /** Waits for a packet. */
        std::vector<char> receive()
        {
            const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds (10);
            while (packets.empty() && std::chrono::steady_clock::now() < deadline)
            {
                char buffer[1024];
                const auto size = ::read (descriptor, buffer, sizeof (buffer));
                if (size > 0)
                    decoder.push (buffer, static_cast<size_t> (size), [this] (const char* data, size_t packetSize) { packets.emplace_back (data, data + packetSize); });
                else
                    std::this_thread::sleep_for (std::chrono::milliseconds (1));
            }

            REQUIRE_FALSE (packets.empty());
            const auto packet = packets.front();
            packets.erase (packets.begin());
            return packet;
        }

        std::string portName;

    private:
        int descriptor;
        osc::slip::Decoder decoder;
        std::vector<std::vector<char>> packets;
    };
}
#endif

TEST_SUITE ("Serial")
{
    TEST_CASE ("Problems with opening a port are reported")
    {
        osc::SerialConnection connection;
        const auto status = connection.connect ({ "not-a-port" });
        CHECK_FALSE (status);
        CHECK (status.getErrorMessage().find ("not-a-port") != std::string::npos);
        CHECK_FALSE (connection.isConnected());
        CHECK_FALSE (connection.send (osc::Message ("/a")));
        CHECK_FALSE (connection.connect ({}));

        osc::SerialPort port;
        std::string errorMessage;
        char buffer[4];
        CHECK_FALSE (port.isOpen());
        CHECK_FALSE (port.write ("a", 1));
        CHECK_FALSE (port.read (buffer, sizeof (buffer), std::chrono::milliseconds (1), errorMessage));
        CHECK_FALSE (errorMessage.empty());
    }

    TEST_CASE ("Available ports can be listed")
    {
        for (const auto& name : osc::SerialConnection::getAvailablePorts())
            CHECK_FALSE (name.empty());
    }

   #ifndef _WIN32
    TEST_CASE ("Messages can be sent both ways")
    {
        FakeDevice device;
        RecordingListener listener;
        osc::SerialConnection connection;
        connection.addListener (listener);

        const auto status = connection.connect ({ device.portName });
        CAPTURE (status.getErrorMessage());
        REQUIRE (status);

        const osc::Message message ("/to/device", 0xC0, 0xDB, "text", 0x0D0A1113); // includes bytes that are special to SLIP or terminals
        CHECK (connection.send (message));
        CHECK (device.receive() == message.encode());

        device.send (osc::Message ("/from/device", 0xC0, 0x0D0A1113));
        device.send (osc::Message ("/again"));
        REQUIRE (listener.waitForEvents (3));

        connection.disconnect();
        CHECK (listener.getEvents() == Events { "connected", "/from/device 192 218763539", "/again", "disconnected" });
    }

    TEST_CASE ("Noise doesn't affect the messages after it")
    {
        FakeDevice device;
        RecordingListener listener;
        osc::SerialConnection connection;
        connection.addListener (listener);
        REQUIRE (connection.connect ({ device.portName }));

        device.send (std::vector<char> { 'n', 'o', 'i', 's', 'e', '\0', '\x11', '\x13', '\x04', '\xff' });
        device.send (osc::Message ("/a"));
        REQUIRE (listener.waitForEvents (3));
        CHECK (listener.getEvents() == Events { "connected", "invalid", "/a" });
    }

    TEST_CASE ("Large messages can be sent both ways")
    {
        FakeDevice device;
        size_t sizeReceived = 0;
        RecordingListener listener;
        listener.onMessage = [&] (const osc::Message& message) { sizeReceived = message[0].getBlob().size(); };
        osc::SerialConnection connection;
        connection.addListener (listener);
        REQUIRE (connection.connect ({ device.portName }));

        const osc::Message message ("/blob", osc::Blob (50000, '\xC0'));
        std::atomic<bool> wasSent { false };
        std::thread sender ([&] { wasSent = connection.send (message); });
        const auto received = device.receive();
        sender.join();
        CHECK (wasSent);
        CHECK (received == message.encode());

        device.send (message);
        REQUIRE (listener.waitForEvents (2));
        connection.disconnect();
        CHECK (sizeReceived == 50000);
    }

    TEST_CASE ("Messages sent by several threads don't get mixed together")
    {
        FakeDevice device;
        osc::SerialConnection connection;
        REQUIRE (connection.connect ({ device.portName }));

        std::vector<std::thread> threads;
        for (int i = 0; i < 4; ++i)
            threads.emplace_back ([&]
            {
                for (int n = 0; n < 50; ++n)
                    connection.send (osc::Message ("/a", "some text to make the message longer", n));
            });

        int numberValid = 0;
        for (int i = 0; i < 200; ++i)
        {
            const auto packet = device.receive();
            numberValid += osc::Message::decode (packet.data(), packet.size()) ? 1 : 0;
        }

        for (auto& thread : threads)
            thread.join();
        CHECK (numberValid == 200);
    }

    TEST_CASE ("Listeners are told if the device is unplugged")
    {
        FakeDevice device;
        RecordingListener listener;
        osc::SerialConnection connection;
        connection.addListener (listener);
        REQUIRE (connection.connect ({ device.portName }));
        REQUIRE (listener.waitForEvents (1));

        device.unplug();
        REQUIRE (listener.waitForEvents (2));
        CHECK_FALSE (connection.isConnected());
        CHECK_FALSE (connection.send (osc::Message ("/a")));
        CHECK (listener.getEvents()[1].find ("disconnected: The serial port") == 0);
    }

    TEST_CASE ("Sending gives up if the device stops accepting data")
    {
        FakeDevice device; // which never reads anything
        osc::SerialConnection connection;
        REQUIRE (connection.connect ({ device.portName }));

        const auto start = std::chrono::steady_clock::now();
        CHECK_FALSE (connection.send (osc::Message ("/blob", osc::Blob (500000))));
        connection.disconnect();
        CHECK (std::chrono::steady_clock::now() - start < std::chrono::seconds (5));
    }

    TEST_CASE ("A port can only be opened once at a time, but can be opened again after closing it")
    {
        FakeDevice device;
        osc::SerialConnection first, second;
        REQUIRE (first.connect ({ device.portName }));
        CHECK (first.connect ({ device.portName })); // replaces the existing connection

        if (::geteuid() != 0) // the administrator is allowed to open it anyway
            CHECK_FALSE (second.connect ({ device.portName }));

        first.disconnect();
        CHECK (second.connect ({ device.portName }));
    }

    TEST_CASE ("Settings are checked")
    {
        FakeDevice device;
        osc::SerialPort::Settings settings;
        settings.portName = device.portName;
        osc::SerialPort port;

        settings.dataBits = 9;
        CHECK_FALSE (port.open (settings));
        settings.dataBits = 8;

        for (const auto baudRate : { 0, -1 })
        {
            settings.baudRate = baudRate;
            CHECK_FALSE (port.open (settings));
        }

        CHECK_FALSE (port.isOpen());
        settings.baudRate = 9600;
        settings.dataBits = 7;
        settings.parity = osc::SerialPort::Parity::Even;
        settings.stopBits = osc::SerialPort::StopBits::Two;
        settings.flowControl = osc::SerialPort::FlowControl::Software;
        CHECK (port.open (settings));

        const auto notAPort = port.open ({ "/dev/null" });
        CHECK_FALSE (notAPort);
        CHECK_FALSE (port.isOpen());
    }
   #endif
}

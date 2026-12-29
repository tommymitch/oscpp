#include "TestHelpers.h"

#include <oscpp/slip/Slip.h>

#include <string>

namespace
{
    using Packets = std::vector<std::string>;

    Packets pushAll (osc::slip::Decoder& decoder, const std::string& bytes)
    {
        Packets packets;
        decoder.push (bytes.data(), bytes.size(), [&] (const char* data, size_t size) { packets.emplace_back (data, size); });
        return packets;
    }

    std::string encodeToString (const std::string& packet)
    {
        const auto frame = osc::slip::encode (packet.data(), packet.size());
        return { frame.begin(), frame.end() };
    }
}

TEST_SUITE ("Slip")
{
    TEST_CASE ("Encoding adds END bytes and escapes special bytes")
    {
        CHECK (encodeToString ("ab") == "\xC0" "ab" "\xC0");
        CHECK (encodeToString ("\xC0") == "\xC0\xDB\xDC\xC0");
        CHECK (encodeToString ("\xDB") == "\xC0\xDB\xDD\xC0");
        CHECK (encodeToString ("\xDC\xDD") == "\xC0\xDC\xDD\xC0");
    }

    TEST_CASE ("Every byte value survives a round trip")
    {
        std::string packet;
        for (int i = 0; i < 256; ++i)
            packet += static_cast<char> (i);

        osc::slip::Decoder decoder;
        CHECK (pushAll (decoder, encodeToString (packet)) == Packets { packet });
    }

    TEST_CASE ("Packets can arrive one byte at a time, or several at once")
    {
        const auto stream = encodeToString ("one") + encodeToString ("t\xC0o") + encodeToString ("three");
        const Packets expected { "one", "t\xC0o", "three" };

        osc::slip::Decoder decoder;
        CHECK (pushAll (decoder, stream) == expected);

        Packets packets;
        for (const auto byte : stream)
            for (auto& packet : pushAll (decoder, std::string (1, byte)))
                packets.push_back (packet);

        CHECK (packets == expected);
    }

    TEST_CASE ("Frames with only a trailing END are accepted")
    {
        osc::slip::Decoder decoder;
        CHECK (pushAll (decoder, "one\xC0" "two\xC0") == Packets { "one", "two" });
    }

    TEST_CASE ("Bad frames are dropped without affecting the next one")
    {
        osc::slip::Decoder decoder (4);
        CHECK (pushAll (decoder, "\xC0" "12345" "\xC0" "1234" "\xC0") == Packets { "1234" });    // too long
        CHECK (pushAll (decoder, "\xC0" "a\xDB" "b" "\xC0" "ok" "\xC0") == Packets { "ok" });    // invalid escape
        CHECK (pushAll (decoder, "\xC0" "a\xDB\xC0" "ok" "\xC0") == Packets { "ok" });           // unfinished escape
    }

    TEST_CASE ("Reset forgets a partly received packet")
    {
        osc::slip::Decoder decoder;
        CHECK (pushAll (decoder, "\xC0" "abc").empty());
        decoder.reset();
        CHECK (pushAll (decoder, "def\xC0") == Packets { "def" });
    }

    TEST_CASE ("A message can be sent through SLIP")
    {
        const osc::Message message ("/example", 0xDB, 0xC0, "text");
        const auto packet = message.encode();
        const auto frame = osc::slip::encode (packet.data(), packet.size());

        int numberReceived = 0;
        osc::slip::Decoder().push (frame.data(), frame.size(), [&] (const char* data, size_t size)
        {
            ++numberReceived;
            const auto received = osc::Message::decode (data, size);
            REQUIRE (received);
            CHECK (*received == message);
        });
        CHECK (numberReceived == 1);
    }
}

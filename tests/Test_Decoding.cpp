#include "TestHelpers.h"

#include <random>
#include <string>

using namespace std::string_literals;

namespace
{
    osc::Error getMessageError (const std::string& data)
    {
        const std::vector<char> copy (data.begin(), data.end());
        return osc::Message::decode (copy.data(), copy.size()).getError();
    }

    osc::Error getBundleError (const std::string& data)
    {
        const std::vector<char> copy (data.begin(), data.end());
        return osc::Bundle::decode (copy.data(), copy.size()).getError();
    }

    const auto header = "#bundle\0\0\0\0\0\0\0\0\1"s;
}

TEST_SUITE ("Decoding")
{
    TEST_CASE ("Messages report why they could not be decoded")
    {
        using osc::Error;
        CHECK (getMessageError ("/a\0\0,\0\0\0"s) == Error::None);
        CHECK (getMessageError ("") == Error::UnexpectedEndOfData);
        CHECK (getMessageError ("/a\0\0,\0\0"s) == Error::SizeIsNotMultipleOfFour);
        CHECK (getMessageError ("a\0\0\0,\0\0\0"s) == Error::AddressDoesNotStartWithSlash);
        CHECK (getMessageError ("/abc") == Error::AddressIsUnterminated);
        CHECK (getMessageError ("/a\0\0"s) == Error::MissingTypeTagString);
        CHECK (getMessageError ("/a\0\0i\0\0\0"s) == Error::MissingTypeTagString);
        CHECK (getMessageError ("/a\0\0,iii"s) == Error::TypeTagStringIsUnterminated);
        CHECK (getMessageError ("/a\0\0,Z\0\0"s) == Error::UnknownTypeTag);
        CHECK (getMessageError ("/a\0\0,i\0\0"s) == Error::UnexpectedEndOfData);
        CHECK (getMessageError ("/a\0\0,h\0\0\0\0\0\0"s) == Error::UnexpectedEndOfData);
        CHECK (getMessageError ("/a\0\0,s\0\0abcd"s) == Error::StringIsUnterminated);
    }

    TEST_CASE ("Blob sizes that are negative or too large are rejected")
    {
        CHECK (getMessageError ("/a\0\0,b\0\0\xff\xff\xff\xf8"s) == osc::Error::InvalidBlobSize);
        CHECK (getMessageError ("/a\0\0,b\0\0\xff\xff\xff\xff"s) == osc::Error::InvalidBlobSize);
        CHECK (getMessageError ("/a\0\0,b\0\0\x7f\xff\xff\xff"s) == osc::Error::InvalidBlobSize);
        CHECK (getMessageError ("/a\0\0,b\0\0\0\0\0\5abcd"s) == osc::Error::InvalidBlobSize);
    }

    TEST_CASE ("Bundles report why they could not be decoded")
    {
        using osc::Error;
        CHECK (getBundleError (header) == Error::None);
        CHECK (getBundleError ("") == Error::UnexpectedEndOfData);
        CHECK (getBundleError ("#bundle\0"s) == Error::UnexpectedEndOfData);
        CHECK (getBundleError ("#bungle\0\0\0\0\0\0\0\0\1"s) == Error::InvalidBundleHeader);
        CHECK (getBundleError (header + "\xff\xff\xff\xf0/aaa"s) == Error::InvalidBundleElementSize);
        CHECK (getBundleError (header + "\0\0\0\0"s) == Error::InvalidBundleElementSize);
        CHECK (getBundleError (header + "\0\0\0\2/a\0\0"s) == Error::InvalidBundleElementSize);
        CHECK (getBundleError (header + "\0\0\0\x10/a\0\0,\0\0\0"s) == Error::InvalidBundleElementSize);
        CHECK (getBundleError (header + "\0\0\0\4abc\0"s) == Error::NotAMessageOrBundle);
        CHECK (getBundleError (header + "\0\0\0\4/a\0\0"s) == Error::MissingTypeTagString);
    }

    TEST_CASE ("Bundles can only be nested to a limited depth")
    {
        osc::Bundle bundle;
        for (int depth = 1; depth < osc::Bundle::maximumDepth; ++depth)
        {
            osc::Bundle outer;
            outer.add (bundle);
            bundle = outer;
        }

        auto data = bundle.encode();
        CHECK (osc::Bundle::decode (data.data(), data.size()));

        osc::Bundle outer;
        outer.add (bundle);
        data = outer.encode();
        CHECK (osc::Bundle::decode (data.data(), data.size()).getError() == osc::Error::BundleNestingTooDeep);
    }

    TEST_CASE ("Packets can be messages or bundles")
    {
        const osc::Message message ("/a", 1);
        osc::Bundle bundle;
        bundle.add (message);

        const auto messageData = message.encode();
        const auto bundleData = bundle.encode();

        const auto messagePacket = osc::Packet::decode (messageData.data(), messageData.size());
        const auto bundlePacket = osc::Packet::decode (bundleData.data(), bundleData.size());
        REQUIRE (messagePacket);
        REQUIRE (bundlePacket);
        CHECK (messagePacket->getAsMessage() == message);
        CHECK (bundlePacket->getAsBundle() == bundle);

        CHECK (osc::Packet::decode (nullptr, 0).getError() == osc::Error::UnexpectedEndOfData);
        CHECK (osc::Packet::decode ("abcd", 4).getError() == osc::Error::NotAMessageOrBundle);
    }

    TEST_CASE ("Damaged packets never cause a crash, and anything decoded can be encoded again")
    {
        osc::Message message ("/some/address", 1, 2.0f, "text", 3.0, int64_t { 4 }, true, 'c', osc::TimeTag(),
                              osc::RgbaColour (1, 2, 3, 4), osc::MidiMessage (1, 2, 3, 4), osc::Blob { 1, 2, 3 });
        message.addAlternateString ("other");
        message.addNil();
        message.addBeginArray();
        message.addEndArray();

        osc::Bundle inner, outer;
        inner.add (message);
        outer.add (inner);
        outer.add (message);
        const auto original = outer.encode();

        std::mt19937 random (1234); // the same every time, so that failures can be reproduced
        const auto pick = [&] (size_t limit) { return std::uniform_int_distribution<size_t> (0, limit - 1) (random); };
        int numberDecoded = 0;

        for (int i = 0; i < 50000; ++i)
        {
            auto data = original;
            for (auto changes = pick (4) + 1; changes > 0; --changes)
                data[pick (data.size())] = static_cast<char> (pick (3) == 0 ? 0xff : pick (256));
            if (pick (3) == 0)
                data.resize (pick (data.size() / 4 + 1) * 4);
            data.shrink_to_fit();

            if (const auto packet = osc::Packet::decode (data.data(), data.size()))
            {
                ++numberDecoded;
                const auto encoded = packet->encode();
                const auto again = osc::Packet::decode (encoded.data(), encoded.size());
                REQUIRE (again);
                REQUIRE (again->encode() == encoded); // compare bytes, as NaN isn't equal to itself
            }
        }

        CHECK (numberDecoded > 0);
    }
}

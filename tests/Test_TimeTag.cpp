#include "TestHelpers.h"

#include <chrono>

TEST_SUITE ("TimeTag")
{
    TEST_CASE ("Defaults to immediately, which is encoded as 1")
    {
        CHECK (osc::TimeTag().isImmediately());
        CHECK (osc::TimeTag().value == 1);
        CHECK (osc::Bundle().getTimeTag().isImmediately());
    }

    TEST_CASE ("Seconds are in the top half and the fraction is in the bottom half")
    {
        const osc::TimeTag timeTag (0x01020304u, 0x05060708u);
        CHECK (timeTag.value == 0x0102030405060708u);
        CHECK (timeTag.getSeconds() == 0x01020304u);
        CHECK (timeTag.getFraction() == 0x05060708u);

        const auto bytes = osc::Bundle (timeTag).encode();
        for (int i = 0; i < 8; ++i)
            CHECK (bytes[static_cast<size_t> (8 + i)] == i + 1);
    }

    TEST_CASE ("Converts to and from system time")
    {
        using namespace std::chrono;
        const system_clock::time_point epoch {};

        CHECK (osc::TimeTag::fromTimePoint (epoch) == osc::TimeTag (2208988800u, 0u));
        CHECK (osc::TimeTag::fromTimePoint (epoch + milliseconds (1500)) == osc::TimeTag (2208988801u, 0x80000000u));

        const auto now = system_clock::now();
        CHECK (osc::TimeTag::fromTimePoint (now).toTimePoint() == now);
    }
}

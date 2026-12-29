#pragma once

#include <chrono>
#include <cstdint>

namespace osc
{

/**
 * An OSC time tag, in the same format as an NTP timestamp: the top 32 bits are seconds since
 * midnight on 1 January 1900 (UTC) and the bottom 32 bits are fractions of a second.
 */
struct TimeTag
{
    /** Creates the special time tag that means "immediately". */
    constexpr TimeTag() noexcept = default;

    constexpr explicit TimeTag (uint64_t rawValue) noexcept : value (rawValue) {}

    constexpr TimeTag (uint32_t seconds, uint32_t fraction) noexcept
        : value ((static_cast<uint64_t> (seconds) << 32) | fraction) {}

    static constexpr TimeTag immediately() noexcept    { return {}; }

    static TimeTag now()    { return fromTimePoint (std::chrono::system_clock::now()); }

    static TimeTag fromTimePoint (std::chrono::system_clock::time_point time)
    {
        using namespace std::chrono;
        const auto sinceEpoch = time.time_since_epoch();
        const auto wholeSeconds = floor<seconds> (sinceEpoch);
        const auto nanos = static_cast<uint64_t> (duration_cast<nanoseconds> (sinceEpoch - wholeSeconds).count());
        return TimeTag (static_cast<uint32_t> (wholeSeconds.count() + secondsFrom1900To1970),
                        static_cast<uint32_t> ((nanos << 32) / 1000000000u));
    }

    /** Converts to a system time. This is not meaningful if isImmediately() is true. */
    std::chrono::system_clock::time_point toTimePoint() const
    {
        using namespace std::chrono;
        const auto nanos = (static_cast<uint64_t> (getFraction()) * 1000000000u + (uint64_t { 1 } << 31)) >> 32; // rounded
        const auto sinceEpoch = seconds (static_cast<int64_t> (getSeconds()) - secondsFrom1900To1970)
                                + nanoseconds (nanos);
        return system_clock::time_point (duration_cast<system_clock::duration> (sinceEpoch));
    }

    constexpr bool isImmediately() const noexcept      { return value == 1; }
    constexpr uint32_t getSeconds() const noexcept     { return static_cast<uint32_t> (value >> 32); }
    constexpr uint32_t getFraction() const noexcept    { return static_cast<uint32_t> (value); }

    constexpr bool operator== (TimeTag other) const noexcept    { return value == other.value; }
    constexpr bool operator!= (TimeTag other) const noexcept    { return value != other.value; }

    uint64_t value = 1;

private:
    static constexpr int64_t secondsFrom1900To1970 = 2208988800;
};

} // namespace osc

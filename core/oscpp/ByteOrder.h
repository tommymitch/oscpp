#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>

/** Internal helpers for reading and writing OSC's big-endian, four byte aligned data. */
namespace osc::detail
{

constexpr size_t getPaddedSize (size_t size) noexcept    { return (size + 3) & ~static_cast<size_t> (3); }

/** The encoded size of a string, including its terminator and padding. */
constexpr size_t getPaddedStringSize (size_t length) noexcept    { return getPaddedSize (length + 1); }

inline uint32_t readUint32 (const char* source) noexcept
{
    uint32_t value = 0;
    for (int i = 0; i < 4; ++i)
        value = (value << 8) | static_cast<unsigned char> (source[i]);
    return value;
}

inline uint64_t readUint64 (const char* source) noexcept
{
    return (static_cast<uint64_t> (readUint32 (source)) << 32) | readUint32 (source + 4);
}

/** The write functions return the position just after the data that they wrote. */
inline char* writeUint32 (char* destination, uint32_t value) noexcept
{
    for (int shift = 24; shift >= 0; shift -= 8)
        *destination++ = static_cast<char> (static_cast<unsigned char> (value >> shift));
    return destination;
}

inline char* writeUint64 (char* destination, uint64_t value) noexcept
{
    return writeUint32 (writeUint32 (destination, static_cast<uint32_t> (value >> 32)), static_cast<uint32_t> (value));
}

/** Writes size bytes followed by enough zeros to fill paddedSize. */
inline char* writePadded (char* destination, const char* source, size_t size, size_t paddedSize) noexcept
{
    if (size > 0)
        std::memcpy (destination, source, size);
    std::memset (destination + size, 0, paddedSize - size);
    return destination + paddedSize;
}

/** Reinterprets the bits of one type as another of the same size. */
template <typename To, typename From>
To bitCast (From from) noexcept
{
    static_assert (sizeof (To) == sizeof (From));
    To to;
    std::memcpy (&to, &from, sizeof (To));
    return to;
}

} // namespace osc::detail

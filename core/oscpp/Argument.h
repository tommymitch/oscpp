#pragma once

#include "TimeTag.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <type_traits>
#include <variant>
#include <vector>

namespace osc
{

struct RgbaColour
{
    constexpr RgbaColour() noexcept = default;
    constexpr RgbaColour (uint8_t r, uint8_t g, uint8_t b, uint8_t a) noexcept : red (r), green (g), blue (b), alpha (a) {}

    constexpr bool operator== (const RgbaColour& other) const noexcept
    {
        return red == other.red && green == other.green && blue == other.blue && alpha == other.alpha;
    }
    constexpr bool operator!= (const RgbaColour& other) const noexcept    { return ! (*this == other); }

    uint8_t red = 0, green = 0, blue = 0, alpha = 0;
};

struct MidiMessage
{
    constexpr MidiMessage() noexcept = default;
    constexpr MidiMessage (uint8_t port, uint8_t statusByte, uint8_t dataByte1, uint8_t dataByte2) noexcept
        : portID (port), status (statusByte), data1 (dataByte1), data2 (dataByte2) {}

    constexpr bool operator== (const MidiMessage& other) const noexcept
    {
        return portID == other.portID && status == other.status && data1 == other.data1 && data2 == other.data2;
    }
    constexpr bool operator!= (const MidiMessage& other) const noexcept    { return ! (*this == other); }

    uint8_t portID = 0, status = 0, data1 = 0, data2 = 0;
};

using Blob = std::vector<char>;

/** The character that represents each argument type in an encoded message. */
enum class TypeTag : char
{
    Int32           = 'i',
    Float32         = 'f',
    String          = 's',
    Blob            = 'b',
    Int64           = 'h',
    Float64         = 'd',
    TimeTag         = 't',
    AlternateString = 'S',
    Character       = 'c',
    RgbaColour      = 'r',
    MidiMessage     = 'm',
    BoolTrue        = 'T',
    BoolFalse       = 'F',
    Null            = 'N',
    Infinitum       = 'I',
    BeginArray      = '[',
    EndArray        = ']'
};

/**
 * A single argument of an OSC message.
 *
 * Check the type with the is...() functions before calling the matching get...() function. Calling
 * a get...() function for the wrong type throws std::bad_variant_access.
 *
 * Strings can't contain null characters in OSC, so they are cut short at the first one.
 */
class Argument
{
public:
    /** Creates a nil argument. */
    Argument() = default;

    Argument (float newValue)                        { setFloat32 (newValue); }
    Argument (double newValue)                       { setFloat64 (newValue); }
    Argument (const char* newValue)                  { setString (newValue); }
    Argument (std::string_view newValue)             { setString (newValue); }
    Argument (const std::string& newValue)           { setString (newValue); }
    Argument (const char* bytes, size_t size)        { setBlob (bytes, size); }
    Argument (Blob newValue)                         { setBlob (std::move (newValue)); }
    Argument (TimeTag newValue)                      { setTimeTag (newValue); }
    Argument (RgbaColour newValue)                   { setRgbaColour (newValue); }
    Argument (MidiMessage newValue)                  { setMidiMessage (newValue); }

    /**
     * Creates an argument from any integer type, a char or a bool. Integers of up to 32 bits are
     * sent as int32 and larger ones as int64. OSC has no unsigned types, so unsigned integers of 32
     * bits or more have to be cast first, to make it clear which type is wanted.
     */
    template <typename Integer, std::enable_if_t<std::is_integral_v<Integer>, int> = 0>
    Argument (Integer newValue)
    {
        if constexpr (std::is_same_v<Integer, bool>)
        {
            setBool (newValue);
        }
        else if constexpr (std::is_same_v<Integer, char>)
        {
            setCharacter (newValue);
        }
        else
        {
            static_assert (std::is_signed_v<Integer> || sizeof (Integer) < 4,
                           "OSC has no unsigned types: cast to int32_t or int64_t");
            if constexpr (sizeof (Integer) <= 4)
                setInt32 (static_cast<int32_t> (newValue));
            else
                setInt64 (static_cast<int64_t> (newValue));
        }
    }

    /** Other pointers would otherwise be silently converted to bool. */
    template <typename Type>
    Argument (const Type*) = delete;

    TypeTag getType() const noexcept;

    /** Returns the argument as text, for logging and debugging. */
    std::string asString() const;

    void setInt32 (int32_t newValue)                 { value = newValue; }
    bool isInt32() const noexcept                    { return is<int32_t>(); }
    int32_t getInt32() const                         { return std::get<int32_t> (value); }

    void setFloat32 (float newValue)                 { value = newValue; }
    bool isFloat32() const noexcept                  { return is<float>(); }
    float getFloat32() const                         { return std::get<float> (value); }

    void setString (std::string_view newValue)       { value = upToNull (newValue); }
    bool isString() const noexcept                   { return is<std::string>(); }
    /** Returns the text of either a string or an alternate string. */
    const std::string& getString() const;

    void setBlob (const char* bytes, size_t size)    { value = Blob (bytes, bytes + size); }
    void setBlob (Blob newValue)                     { value = std::move (newValue); }
    bool isBlob() const noexcept                     { return is<Blob>(); }
    const Blob& getBlob() const                      { return std::get<Blob> (value); }

    void setInt64 (int64_t newValue)                 { value = newValue; }
    bool isInt64() const noexcept                    { return is<int64_t>(); }
    int64_t getInt64() const                         { return std::get<int64_t> (value); }

    void setFloat64 (double newValue)                { value = newValue; }
    bool isFloat64() const noexcept                  { return is<double>(); }
    double getFloat64() const                        { return std::get<double> (value); }

    void setTimeTag (TimeTag newValue)               { value = newValue; }
    bool isTimeTag() const noexcept                  { return is<TimeTag>(); }
    TimeTag getTimeTag() const                       { return std::get<TimeTag> (value); }

    void setAlternateString (std::string_view newValue)    { value = AlternateString { upToNull (newValue) }; }
    bool isAlternateString() const noexcept          { return is<AlternateString>(); }
    const std::string& getAlternateString() const    { return std::get<AlternateString> (value).text; }

    void setCharacter (char newValue)                { value = newValue; }
    bool isCharacter() const noexcept                { return is<char>(); }
    char getCharacter() const                        { return std::get<char> (value); }

    void setRgbaColour (RgbaColour newValue)         { value = newValue; }
    bool isRgbaColour() const noexcept               { return is<RgbaColour>(); }
    RgbaColour getRgbaColour() const                 { return std::get<RgbaColour> (value); }

    void setMidiMessage (MidiMessage newValue)       { value = newValue; }
    bool isMidiMessage() const noexcept              { return is<MidiMessage>(); }
    MidiMessage getMidiMessage() const               { return std::get<MidiMessage> (value); }

    void setBool (bool newValue)                     { value = newValue; }
    bool isBool() const noexcept                     { return is<bool>(); }
    bool getBool() const                             { return std::get<bool> (value); }

    void setNil()                                    { value = Nothing(); }
    bool isNil() const noexcept                      { return is<Nothing>(); }

    void setInfinitum()                              { value = Infinitum(); }
    bool isInfinitum() const noexcept                { return is<Infinitum>(); }

    void setBeginArray()                             { value = BeginArray(); }
    bool isBeginArray() const noexcept               { return is<BeginArray>(); }

    void setEndArray()                               { value = EndArray(); }
    bool isEndArray() const noexcept                 { return is<EndArray>(); }

    /** The number of bytes that encode() writes. This is zero for types that are only a type tag. */
    size_t getEncodedSize() const noexcept;

    /** Writes the argument's data, without its type tag. Returns the number of bytes written, or zero
        if the destination is too small. */
    size_t encode (char* destination, size_t destinationSize) const noexcept;

    bool operator== (const Argument& other) const    { return value == other.value; }
    bool operator!= (const Argument& other) const    { return ! (*this == other); }

private:
    template <typename Derived>
    struct Marker
    {
        friend bool operator== (const Derived&, const Derived&) noexcept    { return true; }
    };
    struct Nothing    : Marker<Nothing> {};
    struct Infinitum  : Marker<Infinitum> {};
    struct BeginArray : Marker<BeginArray> {};
    struct EndArray   : Marker<EndArray> {};

    struct AlternateString
    {
        std::string text;
        friend bool operator== (const AlternateString& a, const AlternateString& b) noexcept    { return a.text == b.text; }
    };

    template <typename Type>
    bool is() const noexcept    { return std::holds_alternative<Type> (value); }

    static std::string upToNull (std::string_view text)    { return std::string (text.substr (0, text.find ('\0'))); }

    std::variant<Nothing, int32_t, float, std::string, Blob, int64_t, double, TimeTag, AlternateString,
                 char, RgbaColour, MidiMessage, bool, Infinitum, BeginArray, EndArray> value;
};

} // namespace osc

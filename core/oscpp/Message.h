#pragma once

#include "Address.h"
#include "Argument.h"
#include "Error.h"

#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace osc
{

/**
 * An OSC message: an address pattern and any number of arguments.
 *
 * @code
 * osc::Message message ("/synth/filter", 440.0f, "lowpass");
 * message.addBool (true);
 * const auto data = message.encode();
 * @endcode
 */
class Message
{
public:
    /** Creates an empty message. It can't be sent until it has an address pattern. */
    Message() = default;

    /** Creates a message with an address pattern, which must start with a slash. If it doesn't then
        the message has no address pattern and isValid() returns false. */
    explicit Message (std::string_view newAddressPattern)    { setAddressPattern (newAddressPattern); }

    /** Creates a message with an address pattern and one or more arguments. */
    template <typename... Arguments, std::enable_if_t<(sizeof... (Arguments) > 0), int> = 0>
    Message (std::string_view newAddressPattern, Arguments&&... newArguments)
        : Message (newAddressPattern)
    {
        arguments.reserve (sizeof... (Arguments));
        (addArgument (Argument (std::forward<Arguments> (newArguments))), ...);
    }

    /** Decodes a message, or returns the reason that the data isn't one. */
    static Result<Message> decode (const char* data, size_t size);

    //==============================================================================================
    const std::string& getAddressPattern() const noexcept    { return addressPattern; }

    /** Replaces the address pattern, leaving it unchanged if there is an error. */
    Error setAddressPattern (std::string_view newAddressPattern);

    /** Adds to the end of the address pattern, leaving it unchanged if there is an error. The new
        parts must start with a slash. */
    Error appendAddressPattern (std::string_view partsToAppend);

    /** Returns true if this message is meant for an address, taking any wildcards in the message's
        address pattern into account. See Address.h for the wildcards. Not real-time safe, as it
        allocates memory if there are any. */
    bool matches (std::string_view address) const    { return addressMatches (addressPattern, address); }

    /** Returns true if the address pattern is exactly the same as this text, ignoring wildcards. */
    bool hasAddressPattern (std::string_view text) const noexcept    { return addressPattern == text; }

    //==============================================================================================
    void addArgument (Argument argument)               { arguments.push_back (std::move (argument)); }

    void addInt32 (int32_t value)                      { addArgument (value); }
    void addFloat32 (float value)                      { addArgument (value); }
    void addString (std::string_view value)            { addArgument (value); }
    void addBlob (const char* bytes, size_t size)      { addArgument (Argument (bytes, size)); }
    void addBlob (Blob value)                          { addArgument (std::move (value)); }
    void addInt64 (int64_t value)                      { addArgument (value); }
    void addFloat64 (double value)                     { addArgument (value); }
    void addTimeTag (TimeTag value)                    { addArgument (value); }
    void addAlternateString (std::string_view value)   { add (&Argument::setAlternateString, value); }
    void addCharacter (char value)                     { addArgument (value); }
    void addRgbaColour (RgbaColour value)              { addArgument (value); }
    void addMidiMessage (MidiMessage value)            { addArgument (value); }
    void addBool (bool value)                          { addArgument (value); }
    void addNil()                                      { add (&Argument::setNil); }
    void addInfinitum()                                { add (&Argument::setInfinitum); }
    void addBeginArray()                               { add (&Argument::setBeginArray); }
    void addEndArray()                                 { add (&Argument::setEndArray); }

    //==============================================================================================
    size_t getNumberOfArguments() const noexcept       { return arguments.size(); }

    // The index must be less than getNumberOfArguments().
    Argument& operator[] (size_t index) noexcept                { assert (index < arguments.size()); return arguments[index]; }
    const Argument& operator[] (size_t index) const noexcept    { assert (index < arguments.size()); return arguments[index]; }

    auto begin() const noexcept                        { return arguments.begin(); }
    auto end() const noexcept                          { return arguments.end(); }

    //==============================================================================================
    /** Returns true if there is no address pattern and there are no arguments. */
    bool isEmpty() const noexcept                      { return addressPattern.empty() && arguments.empty(); }

    /** Returns true if the message has an address pattern and so can be sent. */
    bool isValid() const noexcept                      { return ! addressPattern.empty(); }

    void clear() noexcept;

    /** Returns the message as text, for logging and debugging. */
    std::string toString() const;

    //==============================================================================================
    /** The size of the encoded message in bytes, or zero if the message isn't valid. */
    size_t getEncodedSize() const noexcept;

    /** Writes the encoded message. Returns the number of bytes written, or zero if the message isn't
        valid or the destination is too small. */
    size_t encode (char* destination, size_t destinationSize) const noexcept;

    /** Returns the encoded message, which is empty if the message isn't valid. */
    std::vector<char> encode() const;

    bool operator== (const Message& other) const    { return addressPattern == other.addressPattern && arguments == other.arguments; }
    bool operator!= (const Message& other) const    { return ! (*this == other); }

private:
    template <typename Setter, typename... Values>
    void add (Setter setter, Values... values)
    {
        Argument argument;
        (argument.*setter) (values...);
        addArgument (std::move (argument));
    }

    std::string addressPattern;
    std::vector<Argument> arguments;
};

} // namespace osc

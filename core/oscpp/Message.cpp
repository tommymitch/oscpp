#include "Message.h"
#include "ByteOrder.h"

#include <optional>

namespace osc
{

namespace
{
    /** Works through encoded data, never reading beyond the end of it. */
    class Reader
    {
    public:
        Reader (const char* sourceData, size_t sourceSize) : data (sourceData), remaining (sourceSize) {}

        /** Reads a string and its padding, or nothing if there is no terminator. */
        std::optional<std::string_view> readString() noexcept
        {
            const std::string_view available (data, remaining);
            const auto length = available.find ('\0');

            if (length == std::string_view::npos || ! skip (detail::getPaddedStringSize (length)))
                return {};

            return available.substr (0, length);
        }

        /** Returns the current position and moves past it, or nullptr if there isn't enough data. */
        const char* skip (size_t size) noexcept
        {
            if (size > remaining)
                return nullptr;

            const auto* start = data;
            data += size;
            remaining -= size;
            return start;
        }

        size_t getRemaining() const noexcept    { return remaining; }
        char peek() const noexcept              { return remaining > 0 ? *data : '\0'; }

    private:
        const char* data;
        size_t remaining;
    };

    Error decodeArgument (Reader& reader, char typeTag, Argument& argument)
    {
        switch (static_cast<TypeTag> (typeTag))
        {
            case TypeTag::Int32:
            case TypeTag::Float32:
            case TypeTag::Character:
            case TypeTag::RgbaColour:
            case TypeTag::MidiMessage:
            {
                const auto* data = reader.skip (4);

                if (data == nullptr)
                    return Error::UnexpectedEndOfData;

                const auto byte = [data] (int index) { return static_cast<uint8_t> (data[index]); };

                switch (static_cast<TypeTag> (typeTag))
                {
                    case TypeTag::Int32:      argument.setInt32 (static_cast<int32_t> (detail::readUint32 (data)));        break;
                    case TypeTag::Float32:    argument.setFloat32 (detail::bitCast<float> (detail::readUint32 (data)));    break;
                    case TypeTag::Character:  argument.setCharacter (data[3]);                                             break;
                    case TypeTag::RgbaColour: argument.setRgbaColour ({ byte (0), byte (1), byte (2), byte (3) });         break;
                    default:                  argument.setMidiMessage ({ byte (0), byte (1), byte (2), byte (3) });        break;
                }
                return Error::None;
            }

            case TypeTag::Int64:
            case TypeTag::Float64:
            case TypeTag::TimeTag:
            {
                const auto* data = reader.skip (8);

                if (data == nullptr)
                    return Error::UnexpectedEndOfData;

                const auto bits = detail::readUint64 (data);

                switch (static_cast<TypeTag> (typeTag))
                {
                    case TypeTag::Int64:      argument.setInt64 (static_cast<int64_t> (bits));       break;
                    case TypeTag::Float64:    argument.setFloat64 (detail::bitCast<double> (bits));  break;
                    default:                  argument.setTimeTag (TimeTag (bits));                  break;
                }
                return Error::None;
            }

            case TypeTag::String:
            case TypeTag::AlternateString:
            {
                const auto text = reader.readString();

                if (! text)
                    return Error::StringIsUnterminated;

                if (static_cast<TypeTag> (typeTag) == TypeTag::String)
                    argument.setString (*text);
                else
                    argument.setAlternateString (*text);
                return Error::None;
            }

            case TypeTag::Blob:
            {
                const auto* sizeData = reader.skip (4);

                if (sizeData == nullptr)
                    return Error::UnexpectedEndOfData;

                // A negative size appears here as a very large one. Comparing before padding avoids overflow.
                const size_t size = detail::readUint32 (sizeData);

                if (size > reader.getRemaining())
                    return Error::InvalidBlobSize;

                const auto* data = reader.skip (detail::getPaddedSize (size));

                if (data == nullptr)
                    return Error::InvalidBlobSize;

                argument.setBlob (data, size);
                return Error::None;
            }

            case TypeTag::BoolTrue:    argument.setBool (true);     return Error::None;
            case TypeTag::BoolFalse:   argument.setBool (false);    return Error::None;
            case TypeTag::Null:        argument.setNil();           return Error::None;
            case TypeTag::Infinitum:   argument.setInfinitum();     return Error::None;
            case TypeTag::BeginArray:  argument.setBeginArray();    return Error::None;
            case TypeTag::EndArray:    argument.setEndArray();      return Error::None;
        }

        return Error::UnknownTypeTag;
    }

    Error checkAddressPattern (std::string_view text)
    {
        if (text.empty() || text.front() != '/')
            return Error::AddressDoesNotStartWithSlash;

        if (text.find ('\0') != std::string_view::npos)
            return Error::AddressContainsNull;

        return Error::None;
    }
}

Error Message::setAddressPattern (std::string_view newAddressPattern)
{
    const auto error = checkAddressPattern (newAddressPattern);

    if (error == Error::None)
        addressPattern = newAddressPattern;

    return error;
}

Error Message::appendAddressPattern (std::string_view partsToAppend)
{
    const auto error = checkAddressPattern (partsToAppend);

    if (error == Error::None)
        addressPattern += partsToAppend;

    return error;
}

void Message::clear() noexcept
{
    addressPattern.clear();
    arguments.clear();
}

std::string Message::toString() const
{
    auto text = addressPattern;

    for (const auto& argument : arguments)
        text += " " + argument.asString();

    return text;
}

size_t Message::getEncodedSize() const noexcept
{
    if (! isValid())
        return 0;

    auto size = detail::getPaddedStringSize (addressPattern.size())
                + detail::getPaddedStringSize (arguments.size() + 1); // the type tags start with a comma

    for (const auto& argument : arguments)
        size += argument.getEncodedSize();

    return size;
}

size_t Message::encode (char* destination, size_t destinationSize) const noexcept
{
    const auto encodedSize = getEncodedSize();

    if (encodedSize == 0 || encodedSize > destinationSize)
        return 0;

    auto* position = detail::writePadded (destination, addressPattern.data(), addressPattern.size(),
                                          detail::getPaddedStringSize (addressPattern.size()));

    auto* const typeTags = position;
    *position++ = ',';

    for (const auto& argument : arguments)
        *position++ = static_cast<char> (argument.getType());

    const auto typeTagsLength = arguments.size() + 1;
    position = detail::writePadded (position, nullptr, 0, detail::getPaddedStringSize (typeTagsLength) - typeTagsLength);
    assert (position == typeTags + detail::getPaddedStringSize (typeTagsLength));
    (void) typeTags;

    for (const auto& argument : arguments)
        position += argument.encode (position, static_cast<size_t> (destination + encodedSize - position));

    return encodedSize;
}

std::vector<char> Message::encode() const
{
    std::vector<char> data (getEncodedSize());
    encode (data.data(), data.size());
    return data;
}

Result<Message> Message::decode (const char* data, size_t size)
{
    if (size == 0)
        return Error::UnexpectedEndOfData;

    if (size % 4 != 0)
        return Error::SizeIsNotMultipleOfFour;

    if (*data != '/')
        return Error::AddressDoesNotStartWithSlash;

    Reader reader (data, size);
    const auto address = reader.readString();

    if (! address)
        return Error::AddressIsUnterminated;

    if (reader.peek() != ',')
        return Error::MissingTypeTagString;

    const auto typeTags = reader.readString();

    if (! typeTags)
        return Error::TypeTagStringIsUnterminated;

    Message message;
    message.addressPattern = *address;
    message.arguments.reserve (typeTags->size() - 1);

    for (const auto typeTag : typeTags->substr (1))
    {
        Argument argument;
        const auto error = decodeArgument (reader, typeTag, argument);

        if (error != Error::None)
            return error;

        message.arguments.push_back (std::move (argument));
    }

    return message;
}

} // namespace osc

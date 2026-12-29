#include "Argument.h"
#include "ByteOrder.h"

namespace osc
{

TypeTag Argument::getType() const noexcept
{
    // in the same order as the variant
    static constexpr TypeTag types[] = { TypeTag::Null, TypeTag::Int32, TypeTag::Float32, TypeTag::String,
                                         TypeTag::Blob, TypeTag::Int64, TypeTag::Float64, TypeTag::TimeTag,
                                         TypeTag::AlternateString, TypeTag::Character, TypeTag::RgbaColour,
                                         TypeTag::MidiMessage, TypeTag::BoolTrue, TypeTag::Infinitum,
                                         TypeTag::BeginArray, TypeTag::EndArray };
    static_assert (std::size (types) == std::variant_size_v<decltype (value)>);

    if (const auto* boolean = std::get_if<bool> (&value))
        return *boolean ? TypeTag::BoolTrue : TypeTag::BoolFalse;

    return types[value.index()];
}

const std::string& Argument::getString() const
{
    return isAlternateString() ? getAlternateString() : std::get<std::string> (value);
}

size_t Argument::getEncodedSize() const noexcept
{
    switch (getType())
    {
        case TypeTag::Int32:
        case TypeTag::Float32:
        case TypeTag::Character:
        case TypeTag::RgbaColour:
        case TypeTag::MidiMessage:        return 4;

        case TypeTag::Int64:
        case TypeTag::Float64:
        case TypeTag::TimeTag:            return 8;

        case TypeTag::String:
        case TypeTag::AlternateString:    return detail::getPaddedStringSize (getString().size());
        case TypeTag::Blob:               return 4 + detail::getPaddedSize (getBlob().size());

        case TypeTag::BoolTrue:
        case TypeTag::BoolFalse:
        case TypeTag::Null:
        case TypeTag::Infinitum:
        case TypeTag::BeginArray:
        case TypeTag::EndArray:           break;
    }

    return 0;
}

size_t Argument::encode (char* destination, size_t destinationSize) const noexcept
{
    const auto encodedSize = getEncodedSize();

    if (encodedSize > destinationSize)
        return 0;

    const auto writeBytes = [destination] (uint8_t a, uint8_t b, uint8_t c, uint8_t d)
    {
        detail::writeUint32 (destination, (uint32_t { a } << 24) | (uint32_t { b } << 16) | (uint32_t { c } << 8) | d);
    };

    switch (getType())
    {
        case TypeTag::Int32:      detail::writeUint32 (destination, static_cast<uint32_t> (getInt32()));           break;
        case TypeTag::Float32:    detail::writeUint32 (destination, detail::bitCast<uint32_t> (getFloat32()));     break;
        case TypeTag::Character:  writeBytes (0, 0, 0, static_cast<uint8_t> (getCharacter()));                     break;
        case TypeTag::Int64:      detail::writeUint64 (destination, static_cast<uint64_t> (getInt64()));           break;
        case TypeTag::Float64:    detail::writeUint64 (destination, detail::bitCast<uint64_t> (getFloat64()));     break;
        case TypeTag::TimeTag:    detail::writeUint64 (destination, getTimeTag().value);                           break;

        case TypeTag::RgbaColour:
        {
            const auto colour = getRgbaColour();
            writeBytes (colour.red, colour.green, colour.blue, colour.alpha);
            break;
        }
        case TypeTag::MidiMessage:
        {
            const auto midi = getMidiMessage();
            writeBytes (midi.portID, midi.status, midi.data1, midi.data2);
            break;
        }
        case TypeTag::String:
        case TypeTag::AlternateString:
        {
            const auto& text = getString();
            detail::writePadded (destination, text.data(), text.size(), encodedSize);
            break;
        }
        case TypeTag::Blob:
        {
            const auto& blob = getBlob();
            auto* data = detail::writeUint32 (destination, static_cast<uint32_t> (blob.size()));
            detail::writePadded (data, blob.data(), blob.size(), encodedSize - 4);
            break;
        }

        case TypeTag::BoolTrue:
        case TypeTag::BoolFalse:
        case TypeTag::Null:
        case TypeTag::Infinitum:
        case TypeTag::BeginArray:
        case TypeTag::EndArray:   break;
    }

    return encodedSize;
}

std::string Argument::asString() const
{
    using std::to_string;

    switch (getType())
    {
        case TypeTag::Int32:              return to_string (getInt32());
        case TypeTag::Float32:            return to_string (getFloat32());
        case TypeTag::Int64:              return to_string (getInt64());
        case TypeTag::Float64:            return to_string (getFloat64());
        case TypeTag::TimeTag:            return to_string (getTimeTag().value);
        case TypeTag::String:
        case TypeTag::AlternateString:    return getString();
        case TypeTag::Character:          return std::string ("'") + getCharacter() + "'";
        case TypeTag::BoolTrue:           return "true";
        case TypeTag::BoolFalse:          return "false";
        case TypeTag::Null:               return "Nil";
        case TypeTag::Infinitum:          return "inf";
        case TypeTag::BeginArray:         return "[";
        case TypeTag::EndArray:           return "]";

        case TypeTag::RgbaColour:
        {
            const auto colour = getRgbaColour();
            return "rgba[" + to_string (colour.red) + "," + to_string (colour.green) + ","
                           + to_string (colour.blue) + "," + to_string (colour.alpha) + "]";
        }
        case TypeTag::MidiMessage:
        {
            const auto midi = getMidiMessage();
            return "midi[portID=" + to_string (midi.portID) + ",status=" + to_string (midi.status)
                    + ",data1=" + to_string (midi.data1) + ",data2=" + to_string (midi.data2) + "]";
        }
        case TypeTag::Blob:
        {
            static constexpr char hexDigits[] = "0123456789abcdef";
            std::string text = "blob[";
            const char* separator = "";

            for (const auto c : getBlob())
            {
                const auto byte = static_cast<unsigned char> (c);
                text += separator;
                text += "0x";
                text += hexDigits[byte >> 4];
                text += hexDigits[byte & 0xf];
                separator = ",";
            }

            return text + "]";
        }
    }

    return {};
}

} // namespace osc

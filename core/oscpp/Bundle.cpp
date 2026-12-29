#include "Bundle.h"
#include "ByteOrder.h"

#include <cstring>

namespace osc
{

namespace
{
    constexpr char bundleHeader[8] = { '#', 'b', 'u', 'n', 'd', 'l', 'e', '\0' };
    constexpr size_t bundleHeaderSize = sizeof (bundleHeader) + 8; // includes the time tag
}

void Bundle::add (Packet element)
{
    if (element.isBundle() || element.getAsMessage().isValid())
        elements.push_back (std::move (element));
}

void Bundle::clear() noexcept
{
    timeTag = TimeTag::immediately();
    elements.clear();
}

size_t Bundle::getEncodedSize() const noexcept
{
    auto total = bundleHeaderSize;

    for (const auto& element : elements)
        if (const auto elementSize = element.getEncodedSize(); elementSize > 0)
            total += 4 + elementSize;

    return total;
}

size_t Bundle::encode (char* destination, size_t destinationSize) const noexcept
{
    const auto encodedSize = getEncodedSize();

    if (encodedSize > destinationSize)
        return 0;

    std::memcpy (destination, bundleHeader, sizeof (bundleHeader));
    auto* position = detail::writeUint64 (destination + sizeof (bundleHeader), timeTag.value);

    for (const auto& element : elements)
    {
        const auto elementSize = element.getEncodedSize();

        if (elementSize == 0) // a message whose address pattern was cleared after it was added
            continue;

        position = detail::writeUint32 (position, static_cast<uint32_t> (elementSize));
        position += element.encode (position, elementSize);
    }

    return encodedSize;
}

std::vector<char> Bundle::encode() const
{
    std::vector<char> data (getEncodedSize());
    encode (data.data(), data.size());
    return data;
}

bool Bundle::operator== (const Bundle& other) const
{
    return timeTag == other.timeTag && elements == other.elements;
}

Result<Bundle> Bundle::decode (const char* data, size_t size)
{
    return decode (data, size, 1);
}

Result<Bundle> Bundle::decode (const char* data, size_t size, int depth)
{
    if (depth > maximumDepth)
        return Error::BundleNestingTooDeep;

    if (size % 4 != 0)
        return Error::SizeIsNotMultipleOfFour;

    if (size < bundleHeaderSize)
        return Error::UnexpectedEndOfData;

    if (std::memcmp (data, bundleHeader, sizeof (bundleHeader)) != 0)
        return Error::InvalidBundleHeader;

    Bundle bundle (TimeTag (detail::readUint64 (data + sizeof (bundleHeader))));

    // Every size is a multiple of four, so there are always at least four bytes left in the loop.
    for (auto position = bundleHeaderSize; position < size;)
    {
        const size_t elementSize = detail::readUint32 (data + position); // negative sizes appear as very large ones
        position += 4;

        if (elementSize == 0 || elementSize % 4 != 0 || elementSize > size - position)
            return Error::InvalidBundleElementSize;

        const auto* element = data + position;

        if (*element == '/')
        {
            auto message = Message::decode (element, elementSize);
            if (! message)
                return message.getError();
            bundle.elements.emplace_back (*std::move (message));
        }
        else if (*element == '#')
        {
            auto nested = decode (element, elementSize, depth + 1);
            if (! nested)
                return nested.getError();
            bundle.elements.emplace_back (*std::move (nested));
        }
        else
        {
            return Error::NotAMessageOrBundle;
        }

        position += elementSize;
    }

    return bundle;
}

Result<Packet> Packet::decode (const char* data, size_t size)
{
    if (size == 0)
        return Error::UnexpectedEndOfData;

    if (*data == '/')
    {
        if (auto message = Message::decode (data, size))
            return Packet (*std::move (message));
        else
            return message.getError();
    }

    if (*data == '#')
    {
        if (auto bundle = Bundle::decode (data, size))
            return Packet (*std::move (bundle));
        else
            return bundle.getError();
    }

    return Error::NotAMessageOrBundle;
}

} // namespace osc

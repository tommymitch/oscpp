#pragma once

#include "Error.h"
#include "Message.h"
#include "TimeTag.h"

#include <type_traits>
#include <variant>
#include <vector>

namespace osc
{

class Packet;

/**
 * An OSC bundle: a time tag and any number of elements, which are messages or other bundles.
 *
 * @code
 * osc::Bundle bundle (osc::TimeTag::now());
 * bundle.add (osc::Message ("/synth/gain", 0.5f));
 *
 * for (const auto& element : bundle)
 *     if (element.isMessage())
 *         use (element.getAsMessage());
 * @endcode
 */
class Bundle
{
public:
    /** Creates an empty bundle, to be acted on immediately unless another time tag is given. */
    explicit Bundle (TimeTag newTimeTag = TimeTag::immediately());

    Bundle (const Bundle&);
    Bundle (Bundle&&) noexcept;
    Bundle& operator= (const Bundle&);
    Bundle& operator= (Bundle&&) noexcept;
    ~Bundle();

    /** Decodes a bundle, or returns the reason that the data isn't one. */
    static Result<Bundle> decode (const char* data, size_t size);

    /** The most levels of bundles that decode() accepts, counting the outermost one. */
    static constexpr int maximumDepth = 32;

    TimeTag getTimeTag() const noexcept               { return timeTag; }
    void setTimeTag (TimeTag newTimeTag) noexcept     { timeTag = newTimeTag; }

    /** Adds a copy of a message or bundle to the end. Messages with no address pattern are ignored. */
    void add (Packet element);

    size_t size() const noexcept;
    bool isEmpty() const noexcept;

    /** Removes all of the elements and resets the time tag. */
    void clear() noexcept;

    // The index must be less than size().
    Packet& operator[] (size_t index) noexcept;
    const Packet& operator[] (size_t index) const noexcept;

    std::vector<Packet>::const_iterator begin() const noexcept;
    std::vector<Packet>::const_iterator end() const noexcept;

    size_t getEncodedSize() const noexcept;

    /** Writes the encoded bundle. Returns the number of bytes written, or zero if the destination is
        too small. */
    size_t encode (char* destination, size_t destinationSize) const noexcept;

    std::vector<char> encode() const;

    bool operator== (const Bundle& other) const;
    bool operator!= (const Bundle& other) const    { return ! (*this == other); }

private:
    static Result<Bundle> decode (const char* data, size_t size, int depth);

    TimeTag timeTag;
    std::vector<Packet> elements;
};

/** Either a message or a bundle. This is what gets sent, received and stored inside bundles. */
class Packet
{
public:
    Packet (Message message) : content (std::move (message)) {}
    Packet (Bundle bundle)   : content (std::move (bundle)) {}

    /** Decodes a message or bundle, or returns the reason that the data is neither. */
    static Result<Packet> decode (const char* data, size_t size);

    bool isMessage() const noexcept    { return std::holds_alternative<Message> (content); }
    bool isBundle() const noexcept     { return std::holds_alternative<Bundle> (content); }

    // These throw std::bad_variant_access if the packet is of the other type.
    Message& getAsMessage()                { return std::get<Message> (content); }
    const Message& getAsMessage() const    { return std::get<Message> (content); }
    Bundle& getAsBundle()                  { return std::get<Bundle> (content); }
    const Bundle& getAsBundle() const      { return std::get<Bundle> (content); }

    /** Calls callback (const Message&, TimeTag) for a message, or for every message in a bundle and
        the bundles inside it. The time tag is that of the bundle which directly contains the message,
        or TimeTag::immediately() if it isn't in one. */
    template <typename Callback>
    void forEachMessage (Callback&& callback) const    { visitMessages (callback, TimeTag::immediately()); }

    size_t getEncodedSize() const noexcept
    {
        return std::visit ([] (const auto& c) { return c.getEncodedSize(); }, content);
    }

    /** Writes the encoded packet. Returns the number of bytes written, or zero if it can't be sent or
        the destination is too small. */
    size_t encode (char* destination, size_t destinationSize) const noexcept
    {
        return std::visit ([=] (const auto& c) { return c.encode (destination, destinationSize); }, content);
    }

    std::vector<char> encode() const
    {
        return std::visit ([] (const auto& c) { return c.encode(); }, content);
    }

    bool operator== (const Packet& other) const    { return content == other.content; }
    bool operator!= (const Packet& other) const    { return ! (*this == other); }

private:
    template <typename Callback>
    void visitMessages (Callback& callback, TimeTag timeTag) const
    {
        if (isMessage())
        {
            callback (getAsMessage(), timeTag);
            return;
        }

        const auto& bundle = getAsBundle();

        for (const auto& element : bundle)
            element.visitMessages (callback, bundle.getTimeTag());
    }

    std::variant<Message, Bundle> content;
};

// These need the full definition of Packet, so they can't be inside the Bundle class.
inline Bundle::Bundle (TimeTag newTimeTag) : timeTag (newTimeTag) {}
inline Bundle::Bundle (const Bundle&) = default;
inline Bundle::Bundle (Bundle&&) noexcept = default;
inline Bundle& Bundle::operator= (const Bundle&) = default;
inline Bundle& Bundle::operator= (Bundle&&) noexcept = default;
inline Bundle::~Bundle() = default;

inline size_t Bundle::size() const noexcept     { return elements.size(); }
inline bool Bundle::isEmpty() const noexcept    { return elements.empty(); }

inline Packet& Bundle::operator[] (size_t index) noexcept                { assert (index < size()); return elements[index]; }
inline const Packet& Bundle::operator[] (size_t index) const noexcept    { assert (index < size()); return elements[index]; }

inline std::vector<Packet>::const_iterator Bundle::begin() const noexcept    { return elements.begin(); }
inline std::vector<Packet>::const_iterator Bundle::end() const noexcept      { return elements.end(); }

} // namespace osc

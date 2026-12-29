#pragma once

#include <cassert>
#include <optional>
#include <utility>

namespace osc
{

/** Reasons that decoding or building OSC content can fail. */
enum class Error
{
    None = 0,

    // Any content
    SizeIsNotMultipleOfFour,
    UnexpectedEndOfData,
    NotAMessageOrBundle,

    // Addresses
    AddressDoesNotStartWithSlash,
    AddressContainsNull,
    AddressIsUnterminated,
    AddressPartNotFound,
    DestinationTooSmall,

    // Messages
    MissingTypeTagString,
    TypeTagStringIsUnterminated,
    UnknownTypeTag,
    StringIsUnterminated,
    InvalidBlobSize,

    // Bundles
    InvalidBundleHeader,
    InvalidBundleElementSize,
    BundleNestingTooDeep
};

/** Returns a description of the error, suitable for logging. */
const char* getDescription (Error error) noexcept;

/**
 * The outcome of decoding: either a value, or the reason that there isn't one.
 *
 * @code
 * if (auto message = osc::Message::decode (data, size))
 *     use (*message);
 * else
 *     std::cerr << osc::getDescription (message.getError());
 * @endcode
 */
template <typename Type>
class Result
{
public:
    Result (Type valueToHold) : value (std::move (valueToHold)) {}
    Result (Error errorToHold) : error (errorToHold) { assert (error != Error::None); }

    bool wasOk() const noexcept               { return value.has_value(); }
    explicit operator bool() const noexcept   { return wasOk(); }

    /** Error::None if there is a value. */
    Error getError() const noexcept           { return error; }

    // Only use these after checking that there is a value.
    Type& operator*() & noexcept              { assert (wasOk()); return *value; }
    const Type& operator*() const& noexcept   { assert (wasOk()); return *value; }
    Type&& operator*() && noexcept            { assert (wasOk()); return *std::move (value); }
    Type* operator->() noexcept               { assert (wasOk()); return &*value; }
    const Type* operator->() const noexcept   { assert (wasOk()); return &*value; }

private:
    std::optional<Type> value;
    Error error = Error::None;
};

} // namespace osc

#pragma once

#include <ostream> // doctest needs this to print strings
#include <string>

#include "doctest.h"

#include <oscpp/Bundle.h>
#include <oscpp/Message.h>

/** Decoded content, or empty content that isn't valid if the data couldn't be decoded. */
template <typename Content>
struct DecodedContent : Content
{
    DecodedContent (osc::Result<Content> result) : Content (result ? *result : Content()), wasDecoded (result.wasOk()) {}
    bool isValid() const    { return wasDecoded; }

    bool wasDecoded;
};

template <typename Content>
DecodedContent<Content> decodeForTest (const char* data, size_t size)
{
    // use an allocation of exactly the right size, so that the address sanitizer notices any over-read
    const std::vector<char> copy (data, data + size);
    return Content::decode (copy.data(), copy.size());
}

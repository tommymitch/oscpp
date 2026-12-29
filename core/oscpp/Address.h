#pragma once

#include <string_view>
#include <vector>

/**
 * Functions for OSC addresses, such as "/synth/1/gain", and the patterns that match them.
 *
 * A message contains a pattern, which can match several addresses at once by using these wildcards:
 *
 *   ?          any single character
 *   *          any number of characters, including none
 *   [abc]      any one of these characters. A range such as [a-z] can also be used
 *   [!abc]     any one character except these
 *   {foo,bar}  any one of these pieces of text
 *   //         any number of parts, including none, so "//gain" matches "/gain" and "/synth/1/gain".
 *              This is the only one that can match a slash. It comes from OSC 1.1
 *
 * The matching functions are NOT real-time safe, so don't call them from an audio thread. They allocate
 * memory if the pattern contains wildcards, and whoever sends the message decides whether it does.
 * Match messages on another thread and pass the results to the audio thread instead.
 */
namespace osc
{

/** Returns true if the pattern matches the whole of the address. Patterns with unclosed brackets or
    braces don't match anything. Not real-time safe: see above. */
bool addressMatches (std::string_view pattern, std::string_view address);

/**
 * Returns true if the pattern could match the container address, or anything inside it. For example,
 * "/synth/?/gain" could match addresses inside "/synth" and "/synth/1", but not "/syn" or "/mixer".
 *
 * This lets a program quickly skip groups of addresses that a message can't be meant for.
 * Not real-time safe: see above.
 */
bool addressMatchesInside (std::string_view pattern, std::string_view container);

/** Returns true if the text contains any wildcards. */
bool containsWildcards (std::string_view pattern) noexcept;

/** Returns true if this can be used as the address of something that receives messages: it must start
    with a slash, have no empty parts, and not contain spaces, control characters or # * , ? [ ] { } */
bool isValidAddress (std::string_view address) noexcept;

/** Splits an address or pattern at its slashes, so "/synth/1" gives "synth" and "1". The parts point
    into the original text. Returns nothing if the text doesn't start with a slash. Not real-time safe,
    as it allocates the vector. */
std::vector<std::string_view> getAddressParts (std::string_view address);

} // namespace osc

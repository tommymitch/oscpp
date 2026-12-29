#include "Error.h"

namespace osc
{

const char* getDescription (Error error) noexcept
{
    switch (error)
    {
        case Error::None:                         return "No error";

        case Error::SizeIsNotMultipleOfFour:      return "OSC content size must be a multiple of four";
        case Error::UnexpectedEndOfData:          return "The data ends before the content is complete";
        case Error::NotAMessageOrBundle:          return "The data is neither an OSC message nor an OSC bundle";

        case Error::AddressDoesNotStartWithSlash: return "The address does not start with a slash";
        case Error::AddressContainsNull:          return "The address contains a null character";
        case Error::AddressIsUnterminated:        return "The address is not null terminated";
        case Error::AddressPartNotFound:          return "The address does not have a part at that index";
        case Error::DestinationTooSmall:          return "The destination is too small";

        case Error::MissingTypeTagString:         return "The message has no type tag string";
        case Error::TypeTagStringIsUnterminated:  return "The type tag string is not null terminated";
        case Error::UnknownTypeTag:               return "The message contains an unknown type tag";
        case Error::StringIsUnterminated:         return "A string argument is not null terminated";
        case Error::InvalidBlobSize:              return "A blob argument has an invalid size";

        case Error::InvalidBundleHeader:          return "The bundle does not start with #bundle";
        case Error::InvalidBundleElementSize:     return "A bundle element has an invalid size";
        case Error::BundleNestingTooDeep:         return "Bundles are nested too deeply";
    }

    return "Unknown error";
}

} // namespace osc

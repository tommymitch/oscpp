#include "Address.h"

#include <algorithm>
#include <cstddef>

namespace osc
{

namespace
{
    constexpr auto notFound = std::string_view::npos;

    /**
     * The positions in an address that the pattern could have reached so far, from 0 to its length.
     *
     * Keeping track of every possibility at once means that there is never any need to go back and try
     * again, so a pattern with a lot of wildcards can't take an excessive amount of time to match.
     */
    class Positions
    {
    public:
        explicit Positions (size_t length) : reached (length + 1, 0) {}

        void add (size_t position)               { reached[position] = 1; }
        bool contains (size_t position) const    { return reached[position] != 0; }
        bool isEmpty() const                     { return std::find (reached.begin(), reached.end(), 1) == reached.end(); }

        /** Moves every position forward by one if canMove (index of the item being passed) is true. */
        template <typename Predicate>
        void advance (Predicate&& canMove)
        {
            for (auto position = reached.size() - 1; position > 0; --position)
                reached[position] = reached[position - 1] != 0 && canMove (position - 1);

            reached[0] = 0;
        }

        /** Adds every position after the first one. */
        void addAllAfterFirst()
        {
            std::fill (std::find (reached.begin(), reached.end(), 1), reached.end(), 1);
        }

    private:
        std::vector<char> reached;
    };

    /** Checks a character against the text between square brackets. */
    bool isInBrackets (std::string_view list, char character) noexcept
    {
        const auto isNegated = ! list.empty() && list.front() == '!';

        if (isNegated)
            list.remove_prefix (1);

        for (size_t i = 0; i < list.size(); ++i)
        {
            auto first = list[i], last = list[i];

            if (i + 2 < list.size() && list[i + 1] == '-')
            {
                last = list[i + 2];
                i += 2;
            }

            if (first > last)
                std::swap (first, last);

            if (character >= first && character <= last)
                return ! isNegated;
        }

        return isNegated;
    }

    /** Matches the text between two slashes. */
    bool partMatches (std::string_view pattern, std::string_view text)
    {
        if (pattern.find_first_of ("?*[{") == notFound)
            return pattern == text;

        Positions positions (text.size());
        positions.add (0);

        for (size_t i = 0; i < pattern.size(); ++i)
        {
            const auto symbol = pattern[i];

            if (symbol == '*')
            {
                positions.addAllAfterFirst();
            }
            else if (symbol == '?')
            {
                positions.advance ([] (size_t) { return true; });
            }
            else if (symbol == '[')
            {
                const auto end = pattern.find (']', i);

                if (end == notFound)
                    return false;

                const auto list = pattern.substr (i + 1, end - i - 1);
                positions.advance ([=] (size_t index) { return isInBrackets (list, text[index]); });
                i = end;
            }
            else if (symbol == '{')
            {
                const auto end = pattern.find ('}', i);

                if (end == notFound)
                    return false;

                Positions next (text.size());

                for (auto start = i + 1; start <= end;)
                {
                    const auto optionEnd = std::min (pattern.find (',', start), end);
                    const auto option = pattern.substr (start, optionEnd - start);

                    for (size_t position = 0; position + option.size() <= text.size(); ++position)
                        if (positions.contains (position) && text.substr (position, option.size()) == option)
                            next.add (position + option.size());

                    start = optionEnd + 1;
                }

                positions = std::move (next);
                i = end;
            }
            else
            {
                positions.advance ([=] (size_t index) { return text[index] == symbol; });
            }

            if (positions.isEmpty())
                return false;
        }

        return positions.contains (text.size());
    }

    bool matchParts (std::string_view pattern, const std::vector<std::string_view>& addressParts, bool canGoInside)
    {
        const auto patternParts = getAddressParts (pattern);

        if (patternParts.empty())
            return false;

        const auto numberOfParts = addressParts.size();
        Positions positions (numberOfParts);
        positions.add (0);

        for (size_t i = 0; i < patternParts.size(); ++i)
        {
            const auto part = patternParts[i];

            if (part.empty() && i + 1 < patternParts.size()) // from a double slash
                positions.addAllAfterFirst();
            else
                positions.advance ([&] (size_t index) { return partMatches (part, addressParts[index]); });

            if (canGoInside && positions.contains (numberOfParts))
                return true;

            if (positions.isEmpty())
                return false;
        }

        return positions.contains (numberOfParts);
    }
}

bool addressMatches (std::string_view pattern, std::string_view address)
{
    if (address.empty() || address.front() != '/')
        return false;

    if (! containsWildcards (pattern))
        return pattern == address;

    return matchParts (pattern, getAddressParts (address), false);
}

bool addressMatchesInside (std::string_view pattern, std::string_view container)
{
    if (pattern.empty() || pattern.front() != '/' || container.empty() || container.front() != '/')
        return false;

    if (container.back() == '/')
        container.remove_suffix (1);

    if (container.empty()) // everything is inside "/"
        return true;

    if (! containsWildcards (pattern))
        return pattern.substr (0, container.size()) == container
               && (pattern.size() == container.size() || pattern[container.size()] == '/');

    return matchParts (pattern, getAddressParts (container), true);
}

bool containsWildcards (std::string_view pattern) noexcept
{
    return pattern.find_first_of ("?*[{") != notFound || pattern.find ("//") != notFound;
}

bool isValidAddress (std::string_view address) noexcept
{
    if (address.size() < 2 || address.front() != '/' || address.back() == '/' || address.find ("//") != notFound)
        return false;

    return std::all_of (address.begin(), address.end(), [] (char c)
    {
        return c > ' ' && c < 127 && std::string_view ("#*,?[]{}").find (c) == notFound;
    });
}

std::vector<std::string_view> getAddressParts (std::string_view address)
{
    std::vector<std::string_view> parts;

    if (address.empty() || address.front() != '/')
        return parts;

    parts.reserve (static_cast<size_t> (std::count (address.begin(), address.end(), '/')));

    while (! address.empty())
    {
        address.remove_prefix (1); // the slash
        const auto length = std::min (address.find ('/'), address.size());
        parts.push_back (address.substr (0, length));
        address.remove_prefix (length);
    }

    return parts;
}

} // namespace osc

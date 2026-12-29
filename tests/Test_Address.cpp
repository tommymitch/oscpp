#include "TestHelpers.h"

#include <oscpp/Address.h>

#include <random>

namespace
{
    /** A deliberately simple matcher, to compare with the real one. It tries every possibility in turn,
        so it is only suitable for short patterns. Brackets and braces must be closed. */
    bool simpleMatch (std::string_view pattern, std::string_view address)
    {
        if (pattern.empty())
            return address.empty();

        const auto rest = pattern.substr (1);

        if (pattern.substr (0, 2) == "//")
        {
            if (address.empty() || address[0] != '/')
                return false;

            // skip any number of whole parts
            for (size_t i = 0; i < address.size(); ++i)
                if (address[i] == '/' && simpleMatch (rest, address.substr (i)))
                    return true;
            return false;
        }

        if (pattern[0] == '*')
            return simpleMatch (rest, address)
                   || (! address.empty() && address[0] != '/' && simpleMatch (pattern, address.substr (1)));

        if (pattern[0] == '{')
        {
            const auto end = pattern.find ('}');
            std::string option;
            for (size_t i = 1; i <= end; ++i)
            {
                if (pattern[i] != ',' && pattern[i] != '}')
                {
                    option += pattern[i];
                    continue;
                }
                if (address.substr (0, option.size()) == option
                    && simpleMatch (pattern.substr (end + 1), address.substr (option.size())))
                    return true;
                option.clear();
            }
            return false;
        }

        if (address.empty())
            return false;

        if (pattern[0] == '[')
        {
            const auto end = pattern.find (']');
            const auto isNegated = pattern[1] == '!';
            const auto list = pattern.substr (isNegated ? 2 : 1, end - (isNegated ? 2 : 1));
            return address[0] != '/' && (list.find (address[0]) != list.npos) != isNegated
                   && simpleMatch (pattern.substr (end + 1), address.substr (1));
        }

        return (pattern[0] == address[0] || (pattern[0] == '?' && address[0] != '/')) && simpleMatch (rest, address.substr (1));
    }
}

TEST_SUITE ("Address")
{
    using osc::addressMatches;
    using osc::addressMatchesInside;

    TEST_CASE ("Patterns without wildcards must be the same as the address")
    {
        CHECK (addressMatches ("/a/b", "/a/b"));
        CHECK_FALSE (addressMatches ("/a/b", "/a/c"));
        CHECK_FALSE (addressMatches ("/a/b", "/a"));
        CHECK_FALSE (addressMatches ("/a", "/a/b"));
        CHECK_FALSE (addressMatches ("/a", "/ab"));
        CHECK_FALSE (addressMatches ("/A", "/a"));
    }

    TEST_CASE ("Question marks match one character")
    {
        CHECK (addressMatches ("/a?c", "/abc"));
        CHECK (addressMatches ("/???", "/abc"));
        CHECK_FALSE (addressMatches ("/a?", "/a"));
        CHECK_FALSE (addressMatches ("/a?", "/abc"));
        CHECK_FALSE (addressMatches ("/a?b", "/a/b"));
    }

    TEST_CASE ("Stars match any number of characters within a part")
    {
        CHECK (addressMatches ("/*", "/abc"));
        CHECK (addressMatches ("/a*", "/a"));
        CHECK (addressMatches ("/a*c", "/abbc"));
        CHECK (addressMatches ("/*b*", "/abc"));
        CHECK (addressMatches ("/a*b*c", "/aXbYbZc"));
        CHECK (addressMatches ("/**", "/abc"));
        CHECK (addressMatches ("/*/c", "/a/c"));
        CHECK_FALSE (addressMatches ("/a*b", "/a"));
        CHECK_FALSE (addressMatches ("/a*b", "/ac"));
        CHECK_FALSE (addressMatches ("/*", "/a/b"));
        CHECK_FALSE (addressMatches ("/a*b", "/a/b"));
    }

    TEST_CASE ("Square brackets match one of a list of characters")
    {
        CHECK (addressMatches ("/a[xyz]", "/ay"));
        CHECK (addressMatches ("/a[0-9]", "/a5"));
        CHECK (addressMatches ("/a[9-0]", "/a5"));
        CHECK (addressMatches ("/a[a-cx-z]b", "/ayb"));
        CHECK (addressMatches ("/a[x-]", "/a-"));
        CHECK (addressMatches ("/a[-x]", "/a-"));
        CHECK (addressMatches ("/a[x!]", "/a!"));
        CHECK_FALSE (addressMatches ("/a[0-9]", "/ax"));
        CHECK_FALSE (addressMatches ("/a[0-9]", "/a"));
        CHECK_FALSE (addressMatches ("/a[0-9]", "/a55"));
        CHECK_FALSE (addressMatches ("/a[]", "/ax"));
    }

    TEST_CASE ("Square brackets starting with an exclamation mark match everything else")
    {
        CHECK (addressMatches ("/a[!0-9]", "/ax"));
        CHECK_FALSE (addressMatches ("/a[!0-9]", "/a5"));
        CHECK_FALSE (addressMatches ("/a[!x]", "/a"));
        CHECK_FALSE (addressMatches ("/a[!x]b", "/a/b"));
    }

    TEST_CASE ("Curly braces match any of the options")
    {
        CHECK (addressMatches ("/{foo,bar}", "/foo"));
        CHECK (addressMatches ("/{foo,bar}", "/bar"));
        CHECK (addressMatches ("/{in,out,}put", "/put"));
        CHECK (addressMatches ("/{a,ab}bc", "/abc"));
        CHECK (addressMatches ("/{ab,a}bc", "/abc"));
        CHECK (addressMatches ("/{a,ab}{bc,c}", "/abc"));
        CHECK (addressMatches ("/*{b,bc}d", "/abcd"));
        CHECK_FALSE (addressMatches ("/{foo,bar}", "/foobar"));
        CHECK_FALSE (addressMatches ("/{foo,bar}", "/baz"));
    }

    TEST_CASE ("Double slashes match any number of parts")
    {
        CHECK (addressMatches ("//c", "/c"));
        CHECK (addressMatches ("//c", "/a/b/c"));
        CHECK (addressMatches ("/a//c", "/a/c"));
        CHECK (addressMatches ("/a//c", "/a/b/b/c"));
        CHECK (addressMatches ("//b//d", "/a/b/c/d"));
        CHECK (addressMatches ("//b?/*", "/a/b1/c"));
        CHECK_FALSE (addressMatches ("//c", "/a/c/b"));
        CHECK_FALSE (addressMatches ("//c", "/abc"));
        CHECK_FALSE (addressMatches ("/a//c", "/b/a/c"));
    }

    TEST_CASE ("Invalid patterns and addresses don't match")
    {
        for (const auto* pattern : { "", "a", "*", "/[", "/[a", "/[!", "/[a-", "/{", "/{a", "/{a,", "/*[", "/{a/b}", "/[a/b]" })
        {
            CAPTURE (pattern);
            CHECK_FALSE (addressMatches (pattern, "/a"));
            CHECK_FALSE (addressMatches (pattern, "/a/b"));
        }

        CHECK_FALSE (addressMatches ("*", ""));
        CHECK_FALSE (addressMatches ("a", "a"));
        CHECK_FALSE (addressMatches ("/*", "a"));
    }

    TEST_CASE ("Patterns can be checked against a container")
    {
        CHECK (addressMatchesInside ("/synth/1/gain", "/synth"));
        CHECK (addressMatchesInside ("/synth/1/gain", "/synth/"));
        CHECK (addressMatchesInside ("/synth/1/gain", "/synth/1"));
        CHECK (addressMatchesInside ("/synth/1/gain", "/synth/1/gain"));
        CHECK (addressMatchesInside ("/synth/1/gain", "/"));
        CHECK (addressMatchesInside ("/s*/?/gain", "/synth/1"));
        CHECK (addressMatchesInside ("//gain", "/synth/1"));
        CHECK (addressMatchesInside ("/synth//gain", "/synth/1/filter"));
        CHECK_FALSE (addressMatchesInside ("/synth/1/gain", "/syn"));
        CHECK_FALSE (addressMatchesInside ("/synth/1/gain", "/synth/2"));
        CHECK_FALSE (addressMatchesInside ("/s*/1/gain", "/mixer"));
        CHECK_FALSE (addressMatchesInside ("/s*", "/synth/1"));
        CHECK_FALSE (addressMatchesInside ("/synth", "/synth/1"));
        CHECK_FALSE (addressMatchesInside ("synth", "/"));
    }

    TEST_CASE ("Addresses can be checked and split")
    {
        CHECK (osc::isValidAddress ("/synth/1/gain"));
        for (const auto* address : { "", "/", "a", "/a/", "/a//b", "/a b", "/a#", "/a*", "/a,b", "/a?", "/[a]", "/{a}", "/\x7f", "/\xc3\xa9" })
        {
            CAPTURE (address);
            CHECK_FALSE (osc::isValidAddress (address));
        }

        CHECK_FALSE (osc::containsWildcards ("/synth/1"));
        for (const auto* pattern : { "/a?", "/a*", "/[a]", "/{a}", "//a" })
            CHECK (osc::containsWildcards (pattern));

        using Parts = std::vector<std::string_view>;
        CHECK (osc::getAddressParts ("/synth/1") == Parts { "synth", "1" });
        CHECK (osc::getAddressParts ("//a/") == Parts { "", "a", "" });
        CHECK (osc::getAddressParts ("/") == Parts { "" });
        CHECK (osc::getAddressParts ("synth").empty());
    }

    TEST_CASE ("Messages can be matched")
    {
        const osc::Message message ("/synth/*/gain", 0.5f);
        CHECK (message.matches ("/synth/1/gain"));
        CHECK_FALSE (message.matches ("/synth/1/filter"));
    }

    TEST_CASE ("Patterns with a lot of wildcards are matched quickly")
    {
        // trying each possibility in turn would take longer than the age of the universe
        std::string pattern = "/", parts;
        for (int i = 0; i < 100; ++i)
        {
            pattern += "*a";
            parts += "//a";
        }

        CHECK_FALSE (addressMatches (pattern + "b", "/" + std::string (1000, 'a')));
        CHECK (addressMatches (pattern, "/" + std::string (1000, 'a')));

        std::string address;
        for (int i = 0; i < 300; ++i)
            address += "/a";
        CHECK (addressMatches (parts, address));
        CHECK_FALSE (addressMatches (parts + "/b", address));
    }

    TEST_CASE ("Random patterns give the same results as a simple matcher")
    {
        const std::vector<std::string> pieces { "a", "b", "a", "b", "/", "/", "//", "?", "*", "[a]", "[!a]", "[ab]", "{a,ab}", "{b,}", "{ab,ba,a}" };
        std::mt19937 random (1234);
        const auto pick = [&] (size_t limit) { return std::uniform_int_distribution<size_t> (0, limit - 1) (random); };
        int numberMatched = 0;

        for (int i = 0; i < 50000; ++i)
        {
            std::string pattern = "/", address;

            for (auto n = pick (6) + 1; n > 0; --n)
            {
                const auto& piece = pieces[pick (pieces.size())];
                if (piece[0] != '/' || pattern.back() != '/')
                    pattern += piece;
            }

            if (pattern.back() == '/')
                pattern += "a";

            for (auto parts = pick (3) + 1; parts > 0; --parts)
            {
                address += "/";
                for (auto n = pick (3) + 1; n > 0; --n)
                    address += pick (2) == 0 ? "a" : "b";
            }

            const auto expected = simpleMatch (pattern, address);
            numberMatched += expected ? 1 : 0;

            if (addressMatches (pattern, address) != expected)
                FAIL (pattern << " and " << address << " should " << std::string (expected ? "match" : "not match"));
        }

        CHECK (numberMatched > 1000);
    }

    TEST_CASE ("Random text never causes a crash")
    {
        const std::string symbols = "ab/?*[]{},!-/";
        std::mt19937 random (1234);
        const auto makeText = [&]
        {
            std::string text = "/";
            for (auto n = random() % 12; n > 0; --n)
                text += symbols[random() % symbols.size()];
            text.shrink_to_fit();
            return text;
        };

        for (int i = 0; i < 50000; ++i)
        {
            const auto pattern = makeText(), address = makeText();

            if (addressMatches (pattern, address) && ! addressMatchesInside (pattern, address))
                FAIL (pattern << " matches " << address << " but not as a container");
        }
    }
}

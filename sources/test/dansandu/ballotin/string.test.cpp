#include "dansandu/ballotin/string.hpp"
#include "dansandu/journey/exception.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <vector>

using dansandu::ballotin::string::format;
using dansandu::ballotin::string::join;
using dansandu::ballotin::string::replaceBackSlashes;
using dansandu::ballotin::string::split;
using dansandu::ballotin::string::trim;

TEST_CLASS(StringTest)
{
public:
    TEST_METHOD(join_nonempty_separator_and_list)
    {
        std::vector<int> integers = {1, 2, 3, 4};

        REQUIRE(join(integers, ", ") == "1, 2, 3, 4");
    }

    TEST_METHOD(join_empty_separator_and_nonempty_list)
    {
        std::vector<int> integers = {1, 2, 3, 4};

        REQUIRE(join(integers, "") == "1234");
    }

    TEST_METHOD(join_nonempty_separator_and_empty_list)
    {
        std::vector<int> integers;

        REQUIRE(join(integers, "#") == "");
    }

    TEST_METHOD(join_empty_separator_and_empty_list)
    {
        std::vector<int> integers;

        REQUIRE(join(integers, "") == "");
    }

    TEST_METHOD(format)
    {
        REQUIRE(format(2, " + ", 3, " = ", 5) == "2 + 3 = 5");

        REQUIRE(format("The ", "cat", " jumped the ", "fence", " twice") == "The cat jumped the fence twice");
    }

    TEST_METHOD(split_throws_on_empty_separator)
    {
        REQUIRE_THROW(std::invalid_argument, split("a b c", ""));
    }

    TEST_METHOD(split_ignores_leading_and_trailing_separators)
    {
        const auto expected = std::vector<std::string>{{{"a"}, {"bcd"}, {"ef"}}};

        REQUIRE(split("  a bcd ef ", " ") == expected);
    }

    TEST_METHOD(split_without_separator_occurrence)
    {
        const auto expected = std::vector<std::string>(1, "abc");

        REQUIRE(split("abc", " ") == expected);
    }

    TEST_METHOD(split_empty_string)
    {
        const auto expected = std::vector<std::string>{};

        REQUIRE(split("", " ") == expected);
    }

    TEST_METHOD(split_with_multiple_character_separator)
    {
        const auto expected = std::vector<std::string>{{{"abc"}, {"def"}, {"gh**"}}};

        REQUIRE(split("***abc***def******gh**", "***") == expected);
    }

    TEST_METHOD(trim)
    {
        REQUIRE(trim("") == "");

        REQUIRE(trim("  \t\n") == "");

        REQUIRE(trim("   abc") == "abc");

        REQUIRE(trim("24f\t\t\t") == "24f");

        REQUIRE(trim("  @ $!\t>  ") == "@ $!\t>");

        REQUIRE(trim("gg") == "gg");
    }

    TEST_METHOD(replace_back_slashes)
    {
        REQUIRE(replaceBackSlashes("a/b/c\\d\\\\e/f\\") == "a/b/c/d//e/f/");

        REQUIRE(replaceBackSlashes("") == "");
    }
};

#include "dansandu/ballotin/container.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <map>
#include <sstream>
#include <string>
#include <vector>

using dansandu::ballotin::container::contains;
using dansandu::ballotin::container::pop;
using dansandu::ballotin::container::uniquePushBack;
using dansandu::ballotin::container::operator<<;

TEST_CLASS(ContainerTest)
{
public:
    TEST_METHOD(pop)
    {
        auto stack = std::vector<int>{{7, 11, 13}};

        REQUIRE(pop(stack) == 13);

        REQUIRE(pop(stack) == 11);

        REQUIRE(pop(stack) == 7);
    }

    TEST_METHOD(contains)
    {
        auto container = std::vector<int>{{3, 5, 7, 10}};

        REQUIRE(contains(container, 5));

        REQUIRE(!contains(container, 8));
    }

    TEST_METHOD(unique_push_back_unique)
    {
        auto container = std::vector<int>{{1, 3, 5, 7}};

        uniquePushBack(container, 0);

        const auto expected = std::vector<int>{{1, 3, 5, 7, 0}};

        REQUIRE(container == expected);
    }

    TEST_METHOD(unique_push_back_duplicate)
    {
        auto container = std::vector<int>{{1, 3, 5, 7}};

        uniquePushBack(container, 3);

        const auto expected = std::vector<int>{{1, 3, 5, 7}};

        REQUIRE(container == expected);
    }

    TEST_METHOD(pretty_print_empty_vector)
    {
        auto stream = std::stringstream{};

        stream << std::vector<int>{};

        REQUIRE(stream.str() == "[]");
    }

    TEST_METHOD(pretty_print_singleton_vector)
    {
        auto stream = std::stringstream{};

        stream << std::vector<int>{1};

        REQUIRE(stream.str() == "[1]");
    }

    TEST_METHOD(pretty_print_many_elements_vector)
    {
        auto stream = std::stringstream{};

        stream << std::vector<int>{{1, 2, 3, 4}};

        REQUIRE(stream.str() == "[1, 2, 3, 4]");
    }

    TEST_METHOD(pretty_print_empty_map)
    {
        auto stream = std::stringstream{};

        stream << std::map<std::string, int>{};

        REQUIRE(stream.str() == "{}");
    }

    TEST_METHOD(pretty_print_singleton_map)
    {
        auto stream = std::stringstream{};

        stream << std::map<std::string, int>{{{"key", 17}}};

        REQUIRE(stream.str() == "{key: 17}");
    }

    TEST_METHOD(pretty_print_many_elements_map)
    {
        auto stream = std::stringstream{};

        stream << std::map<std::string, int>{{{"key", 17}, {"other", 20}, {"another", 23}}};

        REQUIRE(stream.str() == "{another: 23, key: 17, other: 20}");
    }
};

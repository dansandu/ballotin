#include "dansandu/ballotin/console.hpp"
#include "dansandu/radiance/radiance.hpp"

using dansandu::ballotin::console::highlightText;
using dansandu::ballotin::console::TextHighlight;

TEST_CASE("console")
{
    SECTION("text highlight")
    {
        SECTION("none")
        {
            const auto actual = highlightText("some text", TextHighlight::None);

            REQUIRE(actual == "some text");
        }

        SECTION("red")
        {
            const auto actual = highlightText("some red text", TextHighlight::Red);

            REQUIRE(actual == "\x1B[31msome red text\x1B[0m");
        }

        SECTION("green")
        {
            const auto actual = highlightText("some green text", TextHighlight::Green);

            REQUIRE(actual == "\x1B[32msome green text\x1B[0m");
        }

        SECTION("yellow")
        {
            const auto actual = highlightText("some yellow text", TextHighlight::Yellow);

            REQUIRE(actual == "\x1B[33msome yellow text\x1B[0m");
        }

        SECTION("blue")
        {
            const auto actual = highlightText("some blue text", TextHighlight::Blue);

            REQUIRE(actual == "\x1B[34msome blue text\x1B[0m");
        }

        SECTION("magenta")
        {
            const auto actual = highlightText("some magenta text", TextHighlight::Magenta);

            REQUIRE(actual == "\x1B[35msome magenta text\x1B[0m");
        }
    }
}

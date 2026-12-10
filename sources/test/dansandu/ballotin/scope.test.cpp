#include "dansandu/ballotin/scope.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <stdexcept>

TEST_CLASS(ScopeTest)
{
public:
    TEST_METHOD(failure_guard_with_success)
    {
        auto triggered = false;

        {
            SCOPE_FAILURE([&] { triggered = true; });
        }

        REQUIRE(!triggered);
    }

    TEST_METHOD(failure_guard_with_failure)
    {
        auto triggered = false;

        const auto failingFunction = [&]()
        {
            SCOPE_FAILURE([&] { triggered = true; });

            throw std::runtime_error("error");
        };

        REQUIRE_THROW(std::runtime_error, failingFunction());

        REQUIRE(triggered);
    }

    TEST_METHOD(success_guard_with_success)
    {
        auto triggered = false;

        {
            SCOPE_SUCCESS([&] { triggered = true; });
        }

        REQUIRE(triggered);
    }

    TEST_METHOD(success_guard_with_failure)
    {
        auto triggered = false;

        const auto failingFunction = [&]()
        {
            SCOPE_SUCCESS([&] { triggered = true; });

            throw std::runtime_error("error");
        };

        REQUIRE_THROW(std::runtime_error, failingFunction());

        REQUIRE(!triggered);
    }

    TEST_METHOD(exit_guard_with_success)
    {
        auto triggered = false;

        {
            SCOPE_EXIT([&] { triggered = true; });
        }

        REQUIRE(triggered);
    }

    TEST_METHOD(exit_guard_with_failure)
    {
        auto triggered = false;

        const auto failingFunction = [&]()
        {
            SCOPE_EXIT([&] { triggered = true; });

            throw std::runtime_error("error");
        };

        REQUIRE_THROW(std::runtime_error, failingFunction());

        REQUIRE(triggered);
    }

    TEST_METHOD(multiple_guards)
    {
        auto counter = 0;

        {
            SCOPE_EXIT([&] { ++counter; });

            SCOPE_EXIT([&] { ++counter; });

            SCOPE_EXIT([&] { ++counter; });

            REQUIRE(counter == 0);
        }

        REQUIRE(counter == 3);
    }
};

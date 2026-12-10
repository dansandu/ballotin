#include "dansandu/ballotin/diagnostics.hpp"
#include "dansandu/radiance/radiance.hpp"

using dansandu::ballotin::diagnostics::TrackedObject;
using dansandu::ballotin::diagnostics::TrackedObjectSession;

TEST_CLASS(DiagnosticsTest)
{
public:
    TEST_METHOD(construction_from_session)
    {
        {
            const auto object = TrackedObject{session_};

            REQUIRE(session_.getCreatedInstances() == 1);

            REQUIRE(session_.getCopyConstructorCalls() == 0);

            REQUIRE(session_.getMoveConstructorCalls() == 0);

            REQUIRE(session_.getCopyAssignmentCalls() == 0);

            REQUIRE(session_.getMoveAssignmentCalls() == 0);

            REQUIRE(session_.getDestructorCalls() == 0);
        }

        REQUIRE(session_.getCreatedInstances() == 1);

        REQUIRE(session_.getCopyConstructorCalls() == 0);

        REQUIRE(session_.getMoveConstructorCalls() == 0);

        REQUIRE(session_.getCopyAssignmentCalls() == 0);

        REQUIRE(session_.getMoveAssignmentCalls() == 0);

        REQUIRE(session_.getDestructorCalls() == 1);
    }

    TEST_METHOD(copy_construction)
    {
        {
            const auto original = TrackedObject{session_};

            const auto copy = original;

            REQUIRE(session_.getCreatedInstances() == 2);

            REQUIRE(session_.getCopyConstructorCalls() == 1);

            REQUIRE(session_.getMoveConstructorCalls() == 0);

            REQUIRE(session_.getCopyAssignmentCalls() == 0);

            REQUIRE(session_.getMoveAssignmentCalls() == 0);

            REQUIRE(session_.getDestructorCalls() == 0);
        }

        REQUIRE(session_.getCreatedInstances() == 2);

        REQUIRE(session_.getCopyConstructorCalls() == 1);

        REQUIRE(session_.getMoveConstructorCalls() == 0);

        REQUIRE(session_.getCopyAssignmentCalls() == 0);

        REQUIRE(session_.getMoveAssignmentCalls() == 0);

        REQUIRE(session_.getDestructorCalls() == 2);
    }

    TEST_METHOD(move_construction)
    {
        {
            auto original = TrackedObject{session_};

            const auto moved = std::move(original);

            REQUIRE(session_.getCreatedInstances() == 2);

            REQUIRE(session_.getCopyConstructorCalls() == 0);

            REQUIRE(session_.getMoveConstructorCalls() == 1);

            REQUIRE(session_.getCopyAssignmentCalls() == 0);

            REQUIRE(session_.getMoveAssignmentCalls() == 0);

            REQUIRE(session_.getDestructorCalls() == 0);
        }

        REQUIRE(session_.getCreatedInstances() == 2);

        REQUIRE(session_.getCopyConstructorCalls() == 0);

        REQUIRE(session_.getMoveConstructorCalls() == 1);

        REQUIRE(session_.getCopyAssignmentCalls() == 0);

        REQUIRE(session_.getMoveAssignmentCalls() == 0);

        REQUIRE(session_.getDestructorCalls() == 2);
    }

    TEST_METHOD(copy_assignment)
    {
        {
            auto original = TrackedObject{session_};

            auto copyAssignee = TrackedObject{session_};

            copyAssignee = original;

            REQUIRE(session_.getCreatedInstances() == 2);

            REQUIRE(session_.getCopyConstructorCalls() == 0);

            REQUIRE(session_.getMoveConstructorCalls() == 0);

            REQUIRE(session_.getCopyAssignmentCalls() == 1);

            REQUIRE(session_.getMoveAssignmentCalls() == 0);

            REQUIRE(session_.getDestructorCalls() == 0);
        }

        REQUIRE(session_.getCreatedInstances() == 2);

        REQUIRE(session_.getCopyConstructorCalls() == 0);

        REQUIRE(session_.getMoveConstructorCalls() == 0);

        REQUIRE(session_.getCopyAssignmentCalls() == 1);

        REQUIRE(session_.getMoveAssignmentCalls() == 0);

        REQUIRE(session_.getDestructorCalls() == 2);
    }

    TEST_METHOD(move_assignment)
    {
        {
            auto original = TrackedObject{session_};

            auto copyAssignee = TrackedObject{session_};

            copyAssignee = std::move(original);

            REQUIRE(session_.getCreatedInstances() == 2);

            REQUIRE(session_.getCopyConstructorCalls() == 0);

            REQUIRE(session_.getMoveConstructorCalls() == 0);

            REQUIRE(session_.getCopyAssignmentCalls() == 0);

            REQUIRE(session_.getMoveAssignmentCalls() == 1);

            REQUIRE(session_.getDestructorCalls() == 0);
        }

        REQUIRE(session_.getCreatedInstances() == 2);

        REQUIRE(session_.getCopyConstructorCalls() == 0);

        REQUIRE(session_.getMoveConstructorCalls() == 0);

        REQUIRE(session_.getCopyAssignmentCalls() == 0);

        REQUIRE(session_.getMoveAssignmentCalls() == 1);

        REQUIRE(session_.getDestructorCalls() == 2);
    }

private:
    TrackedObjectSession session_;
};

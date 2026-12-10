#include "dansandu/ballotin/type_prototype.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <sstream>

using dansandu::ballotin::type_prototype::TypeFeature;
using dansandu::ballotin::type_prototype::TypePrototype;

class CustomTypeTag
{
};

using CustomType = TypePrototype<CustomTypeTag, int, TypeFeature::all>;

TEST_CLASS(TypePrototypeTest)
{
public:
    TEST_METHOD(underlying_conversion)
    {
        REQUIRE(a_.getUnderlying() == ia_);

        REQUIRE(b_.getUnderlying() == ib_);
    }

    TEST_METHOD(addition)
    {
        REQUIRE(a_ + b_ == CustomType{ia_ + ib_});
    }

    TEST_METHOD(in_place_addition)
    {
        a_ += b_;

        REQUIRE(a_.getUnderlying() == ia_ + ib_);

        REQUIRE(b_.getUnderlying() == ib_);
    }

    TEST_METHOD(pre_increment)
    {
        const auto preIncremented = ++a_;

        REQUIRE(preIncremented.getUnderlying() == ia_ + 1);

        REQUIRE(a_.getUnderlying() == ia_ + 1);
    }

    TEST_METHOD(post_increment)
    {
        const auto postIncremented = a_++;

        REQUIRE(postIncremented.getUnderlying() == ia_);

        REQUIRE(a_.getUnderlying() == ia_ + 1);
    }

    TEST_METHOD(subtraction)
    {
        REQUIRE(a_ - b_ == CustomType{ia_ - ib_});
    }

    TEST_METHOD(in_place_subtraction)
    {
        a_ -= b_;

        REQUIRE(a_.getUnderlying() == ia_ - ib_);

        REQUIRE(b_.getUnderlying() == ib_);
    }

    TEST_METHOD(pre_decrement)
    {
        const auto preDecrement = --a_;

        REQUIRE(preDecrement.getUnderlying() == ia_ - 1);

        REQUIRE(a_.getUnderlying() == ia_ - 1);
    }

    TEST_METHOD(post_decrement)
    {
        const auto postDecrement = a_--;

        REQUIRE(postDecrement.getUnderlying() == ia_);

        REQUIRE(a_.getUnderlying() == ia_ - 1);
    }

    TEST_METHOD(multiplication)
    {
        REQUIRE(a_ * b_ == CustomType{ia_ * ib_});
    }

    TEST_METHOD(in_place_multiplication)
    {
        a_ *= b_;

        REQUIRE(a_.getUnderlying() == ia_ * ib_);

        REQUIRE(b_.getUnderlying() == ib_);
    }

    TEST_METHOD(division)
    {
        REQUIRE(a_ / b_ == CustomType{ia_ / ib_});
    }

    TEST_METHOD(in_place_division)
    {
        a_ /= b_;

        REQUIRE(a_.getUnderlying() == ia_ / ib_);

        REQUIRE(b_.getUnderlying() == ib_);
    }

    TEST_METHOD(string_conversion)
    {
        REQUIRE(a_.toString() == "9");

        REQUIRE(b_.toString() == "4");
    }

    TEST_METHOD(stream_conversion_function)
    {
        auto stream = std::stringstream{};

        stream << a_;

        REQUIRE(stream.str() == "9");
    }

    TEST_METHOD(stream_conversion_method)
    {
        auto stream = std::stringstream{};

        a_.toStream(stream);

        REQUIRE(stream.str() == "9");
    }

    TEST_METHOD(relational_operations)
    {
        REQUIRE(a_ == a_);

        REQUIRE(a_ <= a_);

        REQUIRE(a_ >= a_);

        REQUIRE(a_ != b_);

        REQUIRE(b_ < a_);

        REQUIRE(a_ > b_);

        REQUIRE(b_ <= a_);

        REQUIRE(a_ >= b_);
    }

    TEST_METHOD(conversion_from_size_type)
    {
        REQUIRE_THROW(std::out_of_range, CustomType::fromSizeType(std::numeric_limits<size_t>::max()));

        REQUIRE_THROW(std::out_of_range, CustomType::fromSizeType(static_cast<unsigned>(-1)));

        REQUIRE(CustomType::fromSizeType(123456).getUnderlying() == 123456);

        const auto integerMaximum = std::numeric_limits<int>::max();

        REQUIRE(CustomType::fromSizeType(integerMaximum).getUnderlying() == integerMaximum);
    }

private:
    static constexpr auto ia_ = 9;
    static constexpr auto ib_ = 4;

    CustomType a_{ia_};
    CustomType b_{ib_};
};

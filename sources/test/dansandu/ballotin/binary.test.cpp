#include "dansandu/ballotin/binary.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <cstdint>
#include <vector>

using dansandu::ballotin::binary::bitsPerByte;
using dansandu::ballotin::binary::getMostSignificantBits;
using dansandu::ballotin::binary::numberOfBitsToNumberOfBytes;
using dansandu::ballotin::binary::pushBitsLeastSignificant;
using dansandu::ballotin::binary::pushBitsMostSignificant;

using BytesType = std::vector<uint8_t>;

TEST_CLASS(BinaryTest)
{
public:
    TEST_METHOD(number_of_bits_to_number_of_bytes)
    {
        REQUIRE(numberOfBitsToNumberOfBytes(0) == 0uz);

        REQUIRE(numberOfBitsToNumberOfBytes(2) == 1uz);

        REQUIRE(numberOfBitsToNumberOfBytes(8) == 1uz);

        REQUIRE(numberOfBitsToNumberOfBytes(12) == 2uz);

        REQUIRE(numberOfBitsToNumberOfBytes(16) == 2uz);

        REQUIRE(numberOfBitsToNumberOfBytes(17) == 3uz);
    }

    TEST_METHOD(push_bits_least_significant_new_byte_partial_write)
    {
        BytesType output = {};

        size_t bitsCount = 0;

        pushBitsLeastSignificant(output, bitsCount, 0b101U, 3);

        const BytesType expectedOutput = {0b00000101U};

        REQUIRE(output == expectedOutput);

        REQUIRE(output.size() == 1uz);

        REQUIRE(bitsCount == 3uz);
    }

    TEST_METHOD(push_bits_least_significant_previous_byte_partial_write)
    {
        BytesType output = {0b00000101U};

        size_t bitsCount = 3;

        pushBitsLeastSignificant(output, bitsCount, 0b1100U, 4);

        const BytesType expectedOutput = {0b01100101U};

        REQUIRE(output == expectedOutput);

        REQUIRE(output.size() == 1uz);

        REQUIRE(bitsCount == 7uz);
    }

    TEST_METHOD(push_bits_least_significant_previous_byte_write_extending_to_new_byte)
    {
        BytesType output = {0b01100101U};

        size_t bitsCount = 7;

        pushBitsLeastSignificant(output, bitsCount, 0b10011U, 5);

        const BytesType expectedOutput = {0b11100101U, 0b00001001U};

        REQUIRE(output == expectedOutput);

        REQUIRE(output.size() == 2uz);

        REQUIRE(bitsCount == 12uz);
    }

    TEST_METHOD(push_bits_least_significant_previous_byte_fill)
    {
        BytesType output = {0b11100101U, 0b00001111U};

        size_t bitsCount = 12;

        pushBitsLeastSignificant(output, bitsCount, 0b0110, 4);

        const BytesType expectedOutput = {0b11100101U, 0b01101111U};

        REQUIRE(output == expectedOutput);

        REQUIRE(output.size() == 2uz);

        REQUIRE(bitsCount == 16uz);
    }

    TEST_METHOD(push_bits_least_significant_new_byte_fill)
    {
        BytesType output = {0b11100101U, 0b01111111U, 0b00101011U};

        size_t bitsCount = 24;

        pushBitsLeastSignificant(output, bitsCount, 0b00001100U, 8);

        const BytesType expectedOutput = {0b11100101U, 0b01111111U, 0b00101011U, 0b00001100U};

        REQUIRE(output == expectedOutput);

        REQUIRE(output.size() == 4uz);

        REQUIRE(bitsCount == 32uz);
    }

    TEST_METHOD(push_bits_least_significant_sequence)
    {
        const auto sequence = {32, 0, 34, 1, 4, 5, 6, 35, 33};

        const size_t codeSize = 6;

        auto output = BytesType{};

        size_t bitsCount = 0;

        for (const auto code : sequence)
        {
            pushBitsLeastSignificant(output, bitsCount, code, codeSize);
        }

        const BytesType expectedOutput = {0b00100000U, 0b00100000U, 0b00000110U, 0b01000100U,
                                          0b01100001U, 0b10001100U, 0b00100001U};

        REQUIRE(output == expectedOutput);

        REQUIRE(bitsCount == 54uz);
    }

    TEST_METHOD(push_bits_least_significant_large_append)
    {
        BytesType output = {0b00000111};

        size_t bitsCount = 3;

        pushBitsLeastSignificant(output, bitsCount, 0b11111011110111011010, 20);

        const BytesType expectedOutput = {0b11010111, 0b11101110, 0b01111101};

        REQUIRE(output == expectedOutput);
    }

    TEST_METHOD(push_bits_least_significant_full_width_append)
    {
        BytesType output = {0b00000001};

        size_t bitsCount = 1;

        pushBitsLeastSignificant(output, bitsCount, 0xFEDCBA9876543210uz, 64);

        const BytesType expectedOutput = {0x21, 0x64, 0xA8, 0xEC, 0x30, 0x75, 0xB9, 0xFD, 0x01};

        REQUIRE(bitsCount == 65uz);

        REQUIRE(output == expectedOutput);
    }

    TEST_METHOD(push_bits_least_significant_byte_overflow)
    {
        BytesType output = {0b00110100};

        size_t bitsCount = 6;

        pushBitsLeastSignificant(output, bitsCount, 0b00000011, 2);

        const BytesType expectedOutput = {0b11110100};

        REQUIRE(output == expectedOutput);

        REQUIRE(bitsCount == 8uz);
    }

    TEST_METHOD(push_bits_least_significant_byte_underflow)
    {
        BytesType output = {0b10101010};

        size_t bitsCount = 9;

        REQUIRE_THROW(std::invalid_argument, pushBitsLeastSignificant(output, bitsCount, 0b00110011, 6));
    }

    TEST_METHOD(push_bits_most_significant_large_append)
    {
        BytesType output = {0b11100000};

        size_t bitsCount = 3;

        pushBitsMostSignificant(output, bitsCount, 0b01011011101111011111, 20);

        const BytesType expectedOutput = {0b11101011, 0b01110111, 0b10111110};

        REQUIRE(output == expectedOutput);
    }

    TEST_METHOD(push_bits_most_significant_multiple_appends)
    {
        BytesType output = {};

        size_t bitsCount = 0;

        pushBitsMostSignificant(output, bitsCount, 0b010110, 6);

        pushBitsMostSignificant(output, bitsCount, 0b111011, 6);

        const BytesType expectedOutput = {0b01011011, 0b10110000};

        REQUIRE(bitsCount == 12uz);

        REQUIRE(output == expectedOutput);
    }

    TEST_METHOD(push_bits_most_significant_full_width_append)
    {
        BytesType output = {0b10000000};

        size_t bitsCount = 1;

        pushBitsMostSignificant(output, bitsCount, 0xFEDCBA9876543210uz, 64);

        const BytesType expectedOutput = {0b11111111, 0x6E, 0x5D, 0x4C, 0x3B, 0x2A, 0x19, 0x08, 0x00};

        REQUIRE(bitsCount == 65uz);

        REQUIRE(output == expectedOutput);
    }

    TEST_METHOD(get_most_significant_bits_no_bits)
    {
        const size_t offset = 0;

        const size_t count = 0;

        const auto output = getMostSignificantBits(input_, offset, count);

        REQUIRE(output == 0uz);
    }

    TEST_METHOD(get_most_significant_bits_from_0_to_5)
    {
        const size_t offset = 0;

        const size_t count = 5;

        const auto output = getMostSignificantBits(input_, offset, count);

        REQUIRE(output == 0b10110uz);
    }

    TEST_METHOD(get_most_significant_bits_from_7_to_20)
    {
        const size_t offset = 7;

        const size_t count = 13;

        const auto output = getMostSignificantBits(input_, offset, count);

        REQUIRE(output == 0b1011110111110uz);
    }

    TEST_METHOD(get_most_significant_bits_from_13_to_27)
    {
        const size_t offset = 13;

        const size_t count = 14;

        const auto output = getMostSignificantBits(input_, offset, count);

        REQUIRE(output == 0b01111101111110uz);
    }

    TEST_METHOD(get_most_significant_bits_all_bits)
    {
        const size_t offset = 0;

        const size_t count = 32;

        const auto output = getMostSignificantBits(input_, offset, count);

        REQUIRE(output == 0b10110111011110111110111111010100uz);
    }

    TEST_METHOD(get_most_significant_bits_full_width_unaligned)
    {
        const BytesType largeInput = {0xFF, 0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10};

        const size_t offset = 4;

        const size_t count = 64;

        const auto output = getMostSignificantBits(largeInput, offset, count);

        REQUIRE(output == 0xFFEDCBA987654321uz);
    }

    TEST_METHOD(get_most_significant_bits_throws_if_bit_count_overflows_input)
    {
        const size_t offset = 2;

        const size_t count = 31;

        REQUIRE_THROW(std::invalid_argument, getMostSignificantBits(input_, offset, count));
    }

    TEST_METHOD(get_most_significant_bits_throws_if_bit_count_overflows_output)
    {
        constexpr auto size = sizeof(getMostSignificantBits(input_, 0, 0));

        const auto largeInput = BytesType(size + 1);

        const size_t offset = 0;

        const size_t count = largeInput.size() * bitsPerByte;

        REQUIRE_THROW(std::invalid_argument, getMostSignificantBits(largeInput, offset, count));
    }

private:
    const BytesType input_ = {0b10110111, 0b01111011, 0b11101111, 0b11010100};
};

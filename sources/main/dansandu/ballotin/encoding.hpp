#pragma once

#include "dansandu/ballotin/library_export.hpp"

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace dansandu::ballotin::encoding
{

DANSANDU_BALLOTIN_EXPORT const std::array<uint8_t, 64>& getBase64Characters();

DANSANDU_BALLOTIN_EXPORT std::vector<uint8_t> encode64(const std::vector<uint8_t>& bytes);

DANSANDU_BALLOTIN_EXPORT std::vector<uint8_t> decode64(const std::vector<uint8_t>& bytes);

DANSANDU_BALLOTIN_EXPORT std::string codeToString(const std::vector<uint8_t>& bytes);

DANSANDU_BALLOTIN_EXPORT std::vector<uint8_t> stringToCode(const std::string& bytes);

}

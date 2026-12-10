#pragma once

#include "dansandu/ballotin/library_export.hpp"

#include <string>

namespace dansandu::ballotin::console
{

enum class TextHighlight
{
    None,
    Red,
    Green,
    Yellow,
    Blue,
    Magenta,
};

DANSANDU_BALLOTIN_EXPORT std::string highlightText(const std::string& text, const TextHighlight textHighlight);

}

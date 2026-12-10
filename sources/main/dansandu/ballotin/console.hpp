#pragma once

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

PRALINE_EXPORT std::string highlightText(const std::string& text, const TextHighlight textHighlight);

}

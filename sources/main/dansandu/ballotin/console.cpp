#include "dansandu/ballotin/console.hpp"

#include <stdexcept>

namespace dansandu::ballotin::console
{

std::string highlightText(const std::string& text, const TextHighlight textHighlight)
{
    if (text.empty())
    {
        return text;
    }

    switch (textHighlight)
    {
    case TextHighlight::None:
        return text;
    case TextHighlight::Red:
        return "\x1B[31m" + text + "\x1B[0m";
    case TextHighlight::Green:
        return "\x1B[32m" + text + "\x1B[0m";
    case TextHighlight::Yellow:
        return "\x1B[33m" + text + "\x1B[0m";
    case TextHighlight::Blue:
        return "\x1B[34m" + text + "\x1B[0m";
    case TextHighlight::Magenta:
        return "\x1B[35m" + text + "\x1B[0m";
    default:
        throw std::logic_error{"unknown text highlight"};
    }
}

}

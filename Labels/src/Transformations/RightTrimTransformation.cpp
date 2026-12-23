#include "RightTrimTransformation.hpp"
#include <cstddef>
#include <cctype>

std::string RightTrimTransformation::transform(const std::string& text) const {
    std::size_t end = text.size();
    while (end > 0 && std::isspace(static_cast<unsigned char>(text[end - 1])) != 0) {
        --end;
    }
    return text.substr(0, end);
}

bool RightTrimTransformation::equals(const TextTransformation& other) const {
    return dynamic_cast<const RightTrimTransformation*>(&other) != nullptr;
}
#include "LeftTrimTransformation.hpp"
#include <cstddef>
#include <cctype>

std::string LeftTrimTransformation::transform(const std::string& text) const {
    std::size_t start = 0;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start])) != 0) {
        ++start;
    }
    return text.substr(start);
}

bool LeftTrimTransformation::equals(const TextTransformation& other) const {
    return dynamic_cast<const LeftTrimTransformation*>(&other) != nullptr;
}
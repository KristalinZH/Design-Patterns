#include "CapitalizeTransformation.hpp"
#include <cctype>

std::string CapitalizeTransformation::transform(const std::string& text) const {
    if (text.empty()) {
        return text;
    }

    std::string result = text;
    const auto firstChar = static_cast<unsigned char>(result[0]);
    if (std::isalpha(firstChar) != 0) {
        result[0] = static_cast<char>(std::toupper(firstChar));
    }
    return result;
}

bool CapitalizeTransformation::equals(const TextTransformation& other) const {
    return dynamic_cast<const CapitalizeTransformation*>(&other) != nullptr;
}
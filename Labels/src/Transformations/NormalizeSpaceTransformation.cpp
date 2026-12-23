#include "NormalizeSpaceTransformation.hpp"

std::string NormalizeSpaceTransformation::transform(const std::string& text) const {
    std::string result;
    result.reserve(text.size());

    bool previousWasSpace = false;
    for (char ch : text) {
        if (ch == ' ') {
            if (!previousWasSpace) {
                result.push_back(ch);
                previousWasSpace = true;
            }
        } else {
            result.push_back(ch);
            previousWasSpace = false;
        }
    }

    return result;
}

bool NormalizeSpaceTransformation::equals(const TextTransformation& other) const {
    return dynamic_cast<const NormalizeSpaceTransformation*>(&other) != nullptr;
}
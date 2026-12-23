#include "CensorTransformation.hpp"
#include <cstddef>
#include <utility>

CensorTransformation::CensorTransformation(std::string word)
    : word(std::move(word)),
      replacement(this->word.size(), '*') {}

std::string CensorTransformation::transform(const std::string& text) const {
    if (word.empty() || text.empty()) {
        return text;
    }

    std::string result;
    result.reserve(text.size());

    std::size_t pos = 0;
    while (pos < text.size()) {
        const std::size_t found = text.find(word, pos);
        if (found == std::string::npos) {
            result.append(text, pos, std::string::npos);
            break;
        }
        result.append(text, pos, found - pos);
        result.append(replacement);
        pos = found + word.size();
    }

    return result;
}

bool CensorTransformation::equals(const TextTransformation& other) const {
    const auto* otherCensor = dynamic_cast<const CensorTransformation*>(&other);
    return otherCensor != nullptr && word == otherCensor->word;
}

const std::string& CensorTransformation::getWord() const {
    return word;
}
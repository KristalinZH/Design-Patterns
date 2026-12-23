#include "ReplaceTransformation.hpp"

#include <cstddef>
#include <utility>

ReplaceTransformation::ReplaceTransformation(std::string from, std::string to)
    : from(std::move(from)),
      to(std::move(to)) {}

std::string ReplaceTransformation::transform(const std::string& text) const {
    if (from.empty() || text.empty()) {
        return text;
    }

    std::string result;
    result.reserve(text.size());

    std::size_t pos = 0;
    while (pos < text.size()) {
        const std::size_t found = text.find(from, pos);
        if (found == std::string::npos) {
            result.append(text, pos, std::string::npos);
            break;
        }
        result.append(text, pos, found - pos);
        result.append(to);
        pos = found + from.size();
    }

    return result;
}

bool ReplaceTransformation::equals(const TextTransformation& other) const {
    const auto* otherReplace = dynamic_cast<const ReplaceTransformation*>(&other);
    return otherReplace != nullptr && from == otherReplace->from && to == otherReplace->to;
}

const std::string& ReplaceTransformation::getFrom() const {
    return from;
}

const std::string& ReplaceTransformation::getTo() const {
    return to;
}
#include "DecorateTransformation.hpp"

std::string DecorateTransformation::transform(const std::string& text) const {
    return "-={ " + text + " }=-";
}

bool DecorateTransformation::equals(const TextTransformation& other) const {
    return dynamic_cast<const DecorateTransformation*>(&other) != nullptr;
}
#ifndef NORMALIZE_SPACE_TEXT_TRANSFORMATION_HPP
#define NORMALIZE_SPACE_TEXT_TRANSFORMATION_HPP

#include "TextTransformation.hpp"
#include <string>

class NormalizeSpaceTransformation final : public TextTransformation {
public:
    std::string transform(const std::string& text) const override;
    bool equals(const TextTransformation& other) const override;
};

#endif
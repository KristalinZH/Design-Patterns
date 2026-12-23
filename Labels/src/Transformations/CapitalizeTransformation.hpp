#ifndef CAPITELIZE_TEXT_TRANSFORMATION_HPP
#define CAPITELIZE_TEXT_TRANSFORMATION_HPP

#include "TextTransformation.hpp"
#include <string>

class CapitalizeTransformation final : public TextTransformation {
public:
    std::string transform(const std::string& text) const override;
    bool equals(const TextTransformation& other) const override;
};

#endif
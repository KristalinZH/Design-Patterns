#ifndef REPLACE_TEXT_TRANSFORMATION_HPP
#define REPLACE_TEXT_TRANSFORMATION_HPP

#include "TextTransformation.hpp"
#include <string>

class ReplaceTransformation final : public TextTransformation {
public:
    ReplaceTransformation(std::string from, std::string to);

    std::string transform(const std::string& text) const override;
    bool equals(const TextTransformation& other) const override;

    const std::string& getFrom() const;
    const std::string& getTo() const;

private:
    std::string from;
    std::string to;
};

#endif
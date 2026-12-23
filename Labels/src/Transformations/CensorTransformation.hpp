#ifndef CENSOR_TEXT_TRANSFORMATION_HPP
#define CENSOR_TEXT_TRANSFORMATION_HPP

#include "TextTransformation.hpp"
#include <string>

class CensorTransformation final : public TextTransformation {
public:
    explicit CensorTransformation(std::string word);

    std::string transform(const std::string& text) const override;
    bool equals(const TextTransformation& other) const override;

    const std::string& getWord() const;

private:
    std::string word;
    std::string replacement;
};

#endif
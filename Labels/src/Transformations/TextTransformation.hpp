#ifndef TEST_TRANSFORMATION_HPP
#define TEST_TRANSFORMATION_HPP

#include <string>

class TextTransformation {
public:
    TextTransformation() = default;
    virtual ~TextTransformation() = default;

    TextTransformation(const TextTransformation&) = delete;
    TextTransformation& operator=(const TextTransformation&) = delete;
    TextTransformation(TextTransformation&&) = delete;
    TextTransformation& operator=(TextTransformation&&) = delete;

    virtual std::string transform(const std::string& text) const = 0;
    virtual bool equals(const TextTransformation& other) const = 0;
};

#endif
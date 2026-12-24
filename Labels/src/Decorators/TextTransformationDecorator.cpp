#include "TextTransformationDecorator.hpp"
#include <stdexcept>
#include <utility>

TextTransformationDecorator::TextTransformationDecorator(
    std::unique_ptr<Label> subject,
    std::shared_ptr<const TextTransformation> transformation
)
    : LabelDecoratorBase(std::move(subject)),
      transformation(std::move(transformation)) 
{
    if (!this->transformation) {
        throw std::invalid_argument("TextTransformationDecorator transformation cannot be null.");
    }
}

bool TextTransformationDecorator::equals(const LabelDecoratorBase& other) const {
    const auto* otherDecorator = dynamic_cast<const TextTransformationDecorator*>(&other);
    return otherDecorator != nullptr && transformation->equals(*otherDecorator->transformation);
}

const TextTransformation& TextTransformationDecorator::getTransformation() const {
    return *transformation;
}

std::string TextTransformationDecorator::applyTransformation(const std::string& text) {
    return transformation->transform(text);
}
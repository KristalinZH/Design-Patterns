#include "CyclingTransformationsDecorator.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

CyclingTransformationsDecorator::CyclingTransformationsDecorator(
    std::unique_ptr<Label> subject,
    std::vector<std::shared_ptr<const TextTransformation>> transformations
)
    : LabelDecoratorBase(std::move(subject)),
      transformations(std::move(transformations)) 
{
    for (const auto& transformation : this->transformations) {
        if (!transformation) {
            throw std::invalid_argument("CyclingTransformationsDecorator transformations cannot contain null.");
        }
    }
}

bool CyclingTransformationsDecorator::equals(const LabelDecoratorBase& other) const {
    const auto* otherDecorator = dynamic_cast<const CyclingTransformationsDecorator*>(&other);
    if (!otherDecorator) {
        return false;
    }

    return std::equal(
        transformations.begin(),
        transformations.end(),
        otherDecorator->transformations.begin(),
        otherDecorator->transformations.end(),
        [](const auto& lhs, const auto& rhs) { return lhs->equals(*rhs); }
    );
}

const std::vector<std::shared_ptr<const TextTransformation>>& CyclingTransformationsDecorator::getTransformations() const {
    return transformations;
}

std::string CyclingTransformationsDecorator::applyTransformation(const std::string& text) {
    if (transformations.empty()) {
        return text;
    }

    const auto& transformation = transformations[currentIndex];
    currentIndex = (currentIndex + 1) % transformations.size();
    return transformation->transform(text);
}
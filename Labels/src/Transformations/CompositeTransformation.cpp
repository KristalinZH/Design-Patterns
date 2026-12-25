#include "CompositeTransformation.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

CompositeTransformation::CompositeTransformation(std::vector<std::shared_ptr<const TextTransformation>> transformations) : transformations(std::move(transformations)) {
    for (const auto& transformation : this->transformations) {
        if (!transformation) {
            throw std::invalid_argument("CompositeTransformation cannot contain null transformations.");
        }
    }
}

void CompositeTransformation::add(std::shared_ptr<const TextTransformation> transformation) {
    if (!transformation) {
        throw std::invalid_argument("CompositeTransformation cannot add a null transformation.");
    }
    if (transformation.get() == this) {
        throw std::invalid_argument("CompositeTransformation cannot contain itself.");
    }
    transformations.push_back(std::move(transformation));
}

const std::vector<std::shared_ptr<const TextTransformation>>& CompositeTransformation::getTransformations() const {
    return transformations;
}

std::string CompositeTransformation::transform(const std::string& text) const {
    std::string result = text;
    for (const auto& transformation : transformations) {
        result = transformation->transform(result);
    }
    return result;
}

bool CompositeTransformation::equals(const TextTransformation& other) const {
    const auto* otherComposite = dynamic_cast<const CompositeTransformation*>(&other);
    if (!otherComposite) {
        return false;
    }

    return std::equal(
        transformations.begin(),
        transformations.end(),
        otherComposite->transformations.begin(),
        otherComposite->transformations.end(),
        [](const auto& lhs, const auto& rhs) { return lhs->equals(*rhs); }
    );
}
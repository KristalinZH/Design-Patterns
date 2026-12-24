#include "RandomGenerators/Mt19937RandomGenerator.hpp"
#include "RandomTransformationDecorator.hpp"
#include <algorithm>
#include <stdexcept>
#include <cstddef>
#include <utility>

RandomTransformationDecorator::RandomTransformationDecorator(
    std::unique_ptr<Label> subject,
    std::vector<std::shared_ptr<const TextTransformation>> transformations
)
    : RandomTransformationDecorator(
          std::move(subject),
          std::move(transformations),
          std::make_shared<Mt19937RandomGenerator>()
      ) {}

RandomTransformationDecorator::RandomTransformationDecorator(
    std::unique_ptr<Label> subject,
    std::vector<std::shared_ptr<const TextTransformation>> transformations,
    std::shared_ptr<RandomGenerator> randomGenerator
)
    : LabelDecoratorBase(std::move(subject)),
      transformations(std::move(transformations)),
      randomGenerator(std::move(randomGenerator)) {
    if (!this->randomGenerator) {
        throw std::invalid_argument("RandomTransformationDecorator randomGenerator cannot be null.");
    }
    for (const auto& transformation : this->transformations) {
        if (!transformation) {
            throw std::invalid_argument("RandomTransformationDecorator transformations cannot contain null.");
        }
    }
}

bool RandomTransformationDecorator::equals(const LabelDecoratorBase& other) const {
    const auto* otherDecorator = dynamic_cast<const RandomTransformationDecorator*>(&other);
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

const std::vector<std::shared_ptr<const TextTransformation>>&
RandomTransformationDecorator::getTransformations() const {
    return transformations;
}

std::string RandomTransformationDecorator::applyTransformation(const std::string& text) {
    if (transformations.empty()) {
        return text;
    }

    const std::size_t index = randomGenerator->nextIndex(transformations.size());
    return transformations[index]->transform(text);
}
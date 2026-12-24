#ifndef RANDOM_TRANSFORMATION_DECORATOR_HPP
#define RANDOM_TRANSFORMATION_DECORATOR_HPP

#include "Transformations/TextTransformation.hpp"
#include "RandomGenerators/RandomGenerator.hpp"
#include "LabelDecoratorBase.hpp"
#include <memory>
#include <string>
#include <vector>

class RandomTransformationDecorator final : public LabelDecoratorBase {
public:
    RandomTransformationDecorator(
        std::unique_ptr<Label> subject,
        std::vector<std::shared_ptr<const TextTransformation>> transformations
    );

    RandomTransformationDecorator(
        std::unique_ptr<Label> subject,
        std::vector<std::shared_ptr<const TextTransformation>> transformations,
        std::shared_ptr<RandomGenerator> randomGenerator
    );

    bool equals(const LabelDecoratorBase& other) const override;
    const std::vector<std::shared_ptr<const TextTransformation>>& getTransformations() const;

protected:
    std::string applyTransformation(const std::string& text) override;

private:
    std::vector<std::shared_ptr<const TextTransformation>> transformations;
    std::shared_ptr<RandomGenerator> randomGenerator;
};

#endif
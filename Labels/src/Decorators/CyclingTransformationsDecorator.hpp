#ifndef CYCLING_TRANSFORMATIONS_DECORATOR_HPP
#define CYCLING_TRANSFORMATIONS_DECORATOR_HPP

#include "Transformations/TextTransformation.hpp"
#include "LabelDecoratorBase.hpp"
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class CyclingTransformationsDecorator final : public LabelDecoratorBase {
public:
    CyclingTransformationsDecorator(
        std::unique_ptr<Label> subject,
        std::vector<std::shared_ptr<const TextTransformation>> transformations
    );

    bool equals(const LabelDecoratorBase& other) const override;
    const std::vector<std::shared_ptr<const TextTransformation>>& getTransformations() const;

protected:
    std::string applyTransformation(const std::string& text) override;

private:
    std::vector<std::shared_ptr<const TextTransformation>> transformations;
    std::size_t currentIndex = 0;
};

#endif
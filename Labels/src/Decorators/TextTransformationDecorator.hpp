#ifndef TEXT_TRANSFORMATION_DECORATOR_HPP
#define TEXT_TRANSFORMATION_DECORATOR_HPP

#include "Transformations/TextTransformation.hpp"
#include "LabelDecoratorBase.hpp"
#include <memory>
#include <string>

class TextTransformationDecorator final : public LabelDecoratorBase {
public:
    TextTransformationDecorator(
        std::unique_ptr<Label> subject,
        std::shared_ptr<const TextTransformation> transformation
    );

    bool equals(const LabelDecoratorBase& other) const override;
    const TextTransformation& getTransformation() const;

protected:
    std::string applyTransformation(const std::string& text) override;

private:
    std::shared_ptr<const TextTransformation> transformation;
};

#endif
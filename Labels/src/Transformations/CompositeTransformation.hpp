#ifndef COMPOSITE_TEXT_TRANSFORMATION_HPP
#define COMPOSITE_TEXT_TRANSFORMATION_HPP

#include "TextTransformation.hpp"
#include <memory>
#include <string>
#include <vector>


class CompositeTransformation final : public TextTransformation {
public:
    CompositeTransformation() = default;
    explicit CompositeTransformation(std::vector<std::shared_ptr<const TextTransformation>> transformations);

    void add(std::shared_ptr<const TextTransformation> transformation);
    const std::vector<std::shared_ptr<const TextTransformation>>& getTransformations() const;

    std::string transform(const std::string& text) const override;
    bool equals(const TextTransformation& other) const override;

private:
    std::vector<std::shared_ptr<const TextTransformation>> transformations;
};

#endif
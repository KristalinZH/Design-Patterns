#ifndef LABEL_DECORATOR_BASE_HPP
#define LABEL_DECORATOR_BASE_HPP

#include "Labels/Label.hpp"
#include <type_traits>
#include <functional>
#include <utility>
#include <memory>
#include <string>


class LabelDecoratorBase : public Label {
public:
    explicit LabelDecoratorBase(std::unique_ptr<Label> subject);

    std::string getText() final;

    virtual bool equals(const LabelDecoratorBase& other) const = 0;

    static std::unique_ptr<Label> removeDecoratorFrom(
        std::unique_ptr<Label> label,
        const LabelDecoratorBase& target
    );

    static std::unique_ptr<Label> removeDecoratorIf(
        std::unique_ptr<Label> label,
        const std::function<bool(const LabelDecoratorBase&)>& predicate
    );

    template <typename DecoratorT>
    static std::unique_ptr<Label> removeDecoratorByTypeFrom(std::unique_ptr<Label> label) {
        static_assert(
            std::is_base_of_v<LabelDecoratorBase, DecoratorT>,
            "DecoratorT must derive from LabelDecoratorBase."
        );
        return removeDecoratorIf(std::move(label), [](const LabelDecoratorBase& decorator) {
            return dynamic_cast<const DecoratorT*>(&decorator) != nullptr;
        });
    }

protected:
    virtual std::string applyTransformation(const std::string& text) = 0;

private:
    std::unique_ptr<Label> subject;
};

#endif
#include "LabelDecoratorBase.hpp"
#include <stdexcept>
#include <utility>

LabelDecoratorBase::LabelDecoratorBase(std::unique_ptr<Label> subject) : subject(std::move(subject)) {
    if (!this->subject) {
        throw std::invalid_argument("LabelDecoratorBase subject cannot be null.");
    }
}

std::string LabelDecoratorBase::getText() {
    return applyTransformation(subject->getText());
}

std::unique_ptr<Label> LabelDecoratorBase::removeDecoratorFrom(std::unique_ptr<Label> label, const LabelDecoratorBase& target) {
    return removeDecoratorIf(std::move(label), [&target](const LabelDecoratorBase& decorator) {
        return decorator.equals(target);
    });
}

std::unique_ptr<Label> LabelDecoratorBase::removeDecoratorIf(std::unique_ptr<Label> label, const std::function<bool(const LabelDecoratorBase&)>& predicate) {
    if (!label || !predicate) {
        return label;
    }

    auto* decorator = dynamic_cast<LabelDecoratorBase*>(label.get());
    if (!decorator) {
        return label;
    }

    if (predicate(*decorator)) {
        return std::move(decorator->subject);
    }

    decorator->subject = removeDecoratorIf(std::move(decorator->subject), predicate);
    return label;
}
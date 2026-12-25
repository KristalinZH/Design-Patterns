#include "HelpLabel.hpp"
#include <stdexcept>
#include <utility>

HelpLabel::HelpLabel(std::unique_ptr<Label> implementation, std::string helpText)
    : implementation(std::move(implementation)),
      helpText(std::move(helpText)) 
{
    if (!this->implementation) {
        throw std::invalid_argument("HelpLabel implementation cannot be null.");
    }
}

std::string HelpLabel::getText() {
    return implementation->getText();
}

std::string HelpLabel::getHelpText() const {
    return helpText;
}

Label& HelpLabel::getImplementation() {
    return *implementation;
}

const Label& HelpLabel::getImplementation() const {
    return *implementation;
}
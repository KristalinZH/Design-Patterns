#include "RichLabel.hpp"
#include <stdexcept>
#include <utility>

RichLabel::RichLabel(std::string text, std::string color, std::string fontName, int fontSize)
    : text(std::move(text)),
      color(std::move(color)),
      fontName(std::move(fontName)),
      fontSize(fontSize) 
{
    if (this->color.empty()) {
        throw std::invalid_argument("RichLabel color cannot be empty.");
    }
    if (this->fontName.empty()) {
        throw std::invalid_argument("RichLabel font name cannot be empty.");
    }
    if (this->fontSize <= 0) {
        throw std::invalid_argument("RichLabel font size must be positive.");
    }
}

std::string RichLabel::getText() {
    return text;
}

const std::string& RichLabel::getColor() const {
    return color;
}

const std::string& RichLabel::getFontName() const {
    return fontName;
}

int RichLabel::getFontSize() const {
    return fontSize;
}
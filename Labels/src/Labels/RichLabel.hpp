#ifndef RICH_LABEL_HPP
#define RICH_LABEL_HPP

#include "Label.hpp"
#include <string>


class RichLabel : public Label {
public:
    RichLabel(std::string text, std::string color, std::string fontName, int fontSize);

    std::string getText() override;

    const std::string& getColor() const;
    const std::string& getFontName() const;
    int getFontSize() const;

private:
    std::string text;
    std::string color;
    std::string fontName;
    int fontSize;
};

#endif
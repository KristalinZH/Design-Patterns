#ifndef SIMPLE_LABEL_HPP
#define SIMPLE_LABEL_HPP

#include "Label.hpp"
#include <string>

class SimpleLabel : public Label {
public:
    explicit SimpleLabel(std::string value);

    std::string getText() override;

private:
    std::string value;
};

#endif
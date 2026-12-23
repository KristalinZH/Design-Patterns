#ifndef LABEL_HPP
#define LABEL_HPP

#include <string>

class Label {
public:
    Label() = default;
    virtual ~Label() = default;

    Label(const Label&) = delete;
    Label& operator=(const Label&) = delete;
    Label(Label&&) = delete;
    Label& operator=(Label&&) = delete;

    virtual std::string getText() = 0;
};

#endif
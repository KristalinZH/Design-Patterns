#ifndef HELP_LABEL_HPP
#define HELP_LABEL_HPP

#include "Label.hpp"
#include <memory>
#include <string>

class HelpLabel : public Label {
public:
    HelpLabel(std::unique_ptr<Label> implementation, std::string helpText);

    std::string getText() override;
    virtual std::string getHelpText() const;

protected:
    Label& getImplementation();
    const Label& getImplementation() const;

private:
    std::unique_ptr<Label> implementation;
    std::string helpText;
};

#endif
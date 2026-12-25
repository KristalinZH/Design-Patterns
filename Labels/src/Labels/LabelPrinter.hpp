#ifndef LABEL_PRINTER_HPP
#define LABEL_PRINTER_HPP

#include "HelpLabel.hpp"
#include "Label.hpp"
#include <iostream>
#include <ostream>

class LabelPrinter {
public:
    static void print(Label& label, std::ostream& out = std::cout);
    static void printWithHelpText(HelpLabel& label, std::ostream& out = std::cout);
};

#endif
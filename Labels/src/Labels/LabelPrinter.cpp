#include "LabelPrinter.hpp"

void LabelPrinter::print(Label& label, std::ostream& out) {
    out << "Here is a label: " << label.getText() << '\n';
}
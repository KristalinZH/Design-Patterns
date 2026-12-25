#include "LabelPrinter.hpp"

void LabelPrinter::print(Label& label, std::ostream& out) {
    out << "Here is a label: " << label.getText() << '\n';
}

void LabelPrinter::printWithHelpText(HelpLabel& label, std::ostream& out) {
    print(label, out);
    out << "Some help information about this label: " << label.getHelpText() << '\n';
}
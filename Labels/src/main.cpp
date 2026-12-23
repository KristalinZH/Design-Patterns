#include "Labels/LabelPrinter.hpp"
#include "Labels/RichLabel.hpp"
#include "Labels/SimpleLabel.hpp"

int main() {
    SimpleLabel simple("Hello, Labels!");
    RichLabel rich("Styled label", "#FF0000", "Arial", 14);

    LabelPrinter::print(simple);
    LabelPrinter::print(rich);

    return 0;
}
#include "Labels/RichLabel.hpp"
#include "Labels/SimpleLabel.hpp"
#include "Labels/LabelPrinter.hpp"
#include <catch2/catch_test_macros.hpp>
#include <sstream>
#include <memory>

TEST_CASE("LabelPrinter prints SimpleLabel in expected format", "[LabelPrinter]") {
    SimpleLabel label("Hello");
    std::ostringstream out;

    LabelPrinter::print(label, out);

    REQUIRE(out.str() == "Here is a label: Hello\n");
}

TEST_CASE("LabelPrinter prints RichLabel through Label interface", "[LabelPrinter]") {
    std::unique_ptr<Label> label = std::make_unique<RichLabel>("Styled", "green", "Georgia", 18);
    std::ostringstream out;

    LabelPrinter::print(*label, out);

    REQUIRE(out.str() == "Here is a label: Styled\n");
}
#include "Labels/Label.hpp"
#include "Labels/RichLabel.hpp"
#include "Labels/HelpLabel.hpp"
#include "Labels/SimpleLabel.hpp"
#include "Labels/LabelPrinter.hpp"
#include "Labels/CustomLabelProxy.hpp"
#include "Decorators/TextTransformationDecorator.hpp"
#include "Transformations/DecorateTransformation.hpp"
#include "Transformations/CapitalizeTransformation.hpp"
#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include <sstream>
#include <memory>
#include <string>

namespace {

class BracketedHelpLabel final : public HelpLabel {
public:
    using HelpLabel::HelpLabel;

    std::string getHelpText() const override {
        return "[HELP] " + HelpLabel::getHelpText();
    }
};

}

TEST_CASE("HelpLabel bridges help text to SimpleLabel and RichLabel", "[HelpLabel]") {
    SECTION("With SimpleLabel") {
        HelpLabel label(std::make_unique<SimpleLabel>("Username"), "Enter your login name");

        REQUIRE(label.getText() == "Username");
        REQUIRE(label.getHelpText() == "Enter your login name");
    }

    SECTION("With RichLabel") {
        HelpLabel label(
            std::make_unique<RichLabel>("Password", "#CC0000", "Roboto", 14),
            "Must be at least 8 characters"
        );

        REQUIRE(label.getText() == "Password");
        REQUIRE(label.getHelpText() == "Must be at least 8 characters");
    }

    SECTION("Empty help text is allowed") {
        HelpLabel label(std::make_unique<SimpleLabel>("Plain"), "");
        REQUIRE(label.getText() == "Plain");
        REQUIRE(label.getHelpText().empty());
    }
}

TEST_CASE("HelpLabel bridges help text to CustomLabelProxy without breaking laziness or timeout", "[HelpLabel]") {
    std::istringstream in("initial\ny\nupdated\n");
    std::ostringstream out;

    HelpLabel label(
        std::make_unique<CustomLabelProxy>(2, in, out),
        "Type a custom value"
    );

    REQUIRE(out.str().empty());
    REQUIRE(label.getHelpText() == "Type a custom value");
    REQUIRE(out.str().empty());

    REQUIRE(label.getText() == "initial");
    REQUIRE(label.getText() == "initial");

    REQUIRE(label.getText() == "updated");
    REQUIRE(label.getHelpText() == "Type a custom value");
}

TEST_CASE("HelpLabel works with decorated labels", "[HelpLabel]") {
    std::unique_ptr<Label> decorated = std::make_unique<SimpleLabel>("hello world");
    decorated = std::make_unique<TextTransformationDecorator>(
        std::move(decorated),
        std::make_shared<CapitalizeTransformation>()
    );
    decorated = std::make_unique<TextTransformationDecorator>(
        std::move(decorated),
        std::make_shared<DecorateTransformation>()
    );

    HelpLabel label(std::move(decorated), "Greeting banner");

    REQUIRE(label.getText() == "-={ Hello world }=-");
    REQUIRE(label.getHelpText() == "Greeting banner");
}

TEST_CASE("LabelPrinter prints HelpLabel with and without help text", "[HelpLabel][LabelPrinter]") {
    HelpLabel label(
        std::make_unique<RichLabel>("Submit", "green", "Arial", 12),
        "Saves the current form"
    );

    SECTION("LabelPrinter::print treats HelpLabel as a regular Label") {
        std::ostringstream out;
        LabelPrinter::print(label, out);
        REQUIRE(out.str() == "Here is a label: Submit\n");
    }

    SECTION("LabelPrinter::printWithHelpText prints both label and help text") {
        std::ostringstream out;
        LabelPrinter::printWithHelpText(label, out);
        REQUIRE(
            out.str() ==
            "Here is a label: Submit\n"
            "Some help information about this label: Saves the current form\n"
        );
    }
}

TEST_CASE("HelpLabel abstraction can be refined independently of Label implementations", "[HelpLabel]") {
    BracketedHelpLabel label(
        std::make_unique<RichLabel>("Status", "blue", "Arial", 10),
        "Shows connection state"
    );

    std::ostringstream out;
    LabelPrinter::printWithHelpText(label, out);

    REQUIRE(
        out.str() ==
        "Here is a label: Status\n"
        "Some help information about this label: [HELP] Shows connection state\n"
    );
}

TEST_CASE("HelpLabel rejects null implementation", "[HelpLabel]") {
    REQUIRE_THROWS_AS(HelpLabel(nullptr, "Some help"), std::invalid_argument);
}
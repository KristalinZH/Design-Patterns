#include "Labels/Label.hpp"
#include "Labels/HelpLabel.hpp"
#include "Labels/RichLabel.hpp"
#include "Labels/SimpleLabel.hpp"
#include "App/InteractiveLabelBuilder.hpp"
#include "RandomGenerators/RandomGenerator.hpp"
#include "Factories/CensorTransformationFactory.hpp"
#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include <cstddef>
#include <sstream>
#include <memory>
#include <vector>

namespace {

class StubRandomGenerator final : public RandomGenerator {
public:
    explicit StubRandomGenerator(std::vector<std::size_t> sequence)
        : sequence(std::move(sequence)) {}

    std::size_t nextIndex(std::size_t /*bound*/) override {
        const std::size_t value = sequence[cursor % sequence.size()];
        ++cursor;
        return value;
    }

private:
    std::vector<std::size_t> sequence;
    std::size_t cursor = 0;
};

}

TEST_CASE("InteractiveLabelBuilder creates SimpleLabel without decorators or help text", "[InteractiveLabelBuilder]") {
    std::istringstream in(
        "1\n"           // SimpleLabel
        "hello world\n" // text
        "0\n"           // no decorators
        "n\n"           // no help text
    );
    std::ostringstream out;

    auto rng = std::make_shared<StubRandomGenerator>(std::vector<std::size_t>{0});
    auto censorFactory = std::make_shared<CensorTransformationFactory>();
    InteractiveLabelBuilder builder(in, out, rng, censorFactory);

    std::unique_ptr<Label> label = builder.buildLabel();

    REQUIRE(label != nullptr);
    REQUIRE(dynamic_cast<HelpLabel*>(label.get()) == nullptr);
    REQUIRE(label->getText() == "hello world");
}

TEST_CASE("InteractiveLabelBuilder creates RichLabel and re-prompts on invalid inputs", "[InteractiveLabelBuilder]") {
    std::istringstream in(
        "2\n"       // RichLabel
        "Title\n"   // text
        "\n"        // invalid empty color -> re-prompt
        "#FF0000\n" // valid color
        "Arial\n"   // font name
        "abc\n"     // invalid font size -> re-prompt
        "-5\n"      // invalid non-positive font size -> re-prompt
        "16\n"      // valid font size
        "0\n"       // no decorators
        "n\n"       // no help text
    );
    std::ostringstream out;

    auto rng = std::make_shared<StubRandomGenerator>(std::vector<std::size_t>{0});
    auto censorFactory = std::make_shared<CensorTransformationFactory>();
    InteractiveLabelBuilder builder(in, out, rng, censorFactory);

    std::unique_ptr<Label> label = builder.buildLabel();
    auto* richLabel = dynamic_cast<RichLabel*>(label.get());

    REQUIRE(richLabel != nullptr);
    REQUIRE(richLabel->getText() == "Title");
    REQUIRE(richLabel->getColor() == "#FF0000");
    REQUIRE(richLabel->getFontName() == "Arial");
    REQUIRE(richLabel->getFontSize() == 16);
}

TEST_CASE("InteractiveLabelBuilder creates CustomLabelProxy using injected streams", "[InteractiveLabelBuilder]") {
    std::istringstream in(
        "3\n"      // CustomLabelProxy
        "y\n"      // enable timeout
        "2\n"      // timeout = 2
        "0\n"      // no decorators
        "n\n"      // no help text
        "first\n"  // lazy read on 1st getText()
        "y\n"      // accept change on 3rd getText()
        "second\n" // updated text
    );
    std::ostringstream out;

    auto rng = std::make_shared<StubRandomGenerator>(std::vector<std::size_t>{0});
    auto censorFactory = std::make_shared<CensorTransformationFactory>();
    InteractiveLabelBuilder builder(in, out, rng, censorFactory);

    std::unique_ptr<Label> label = builder.buildLabel();

    REQUIRE(label->getText() == "first");
    REQUIRE(label->getText() == "first");
    REQUIRE(label->getText() == "second");
}

TEST_CASE("InteractiveLabelBuilder combines Composite, Flyweight Censor, Random DI, and HelpLabel", "[InteractiveLabelBuilder]") {
    std::istringstream in(
        "1\n"             // SimpleLabel
        "  abc   bad  \n" // text
        "1\n"             // Decorator 1: Single transformation
        "8\n"             // CompositeTransformation
        "2\n"             //   LeftTrim
        "3\n"             //   RightTrim
        "4\n"             //   NormalizeSpace
        "0\n"             //   Done composite
        "1\n"             // Decorator 2: Single transformation
        "6\n"             // Censor (goes through injected CensorTransformationFactory)
        "bad\n"           // word (length 3 -> cached flyweight)
        "2\n"             // Decorator 3: RandomTransformationDecorator (uses injected RNG)
        "1\n"             //   Capitalize
        "5\n"             //   Decorate
        "0\n"             //   Done random list
        "0\n"             // Done decorators
        "y\n"             // Add help text
        "User comment\n"  // help text
    );
    std::ostringstream out;

    auto rng = std::make_shared<StubRandomGenerator>(std::vector<std::size_t>{1, 0});
    auto censorFactory = std::make_shared<CensorTransformationFactory>();
    InteractiveLabelBuilder builder(in, out, rng, censorFactory);

    std::unique_ptr<Label> label = builder.buildLabel();
    auto* helpLabel = dynamic_cast<HelpLabel*>(label.get());

    REQUIRE(helpLabel != nullptr);
    REQUIRE(helpLabel->getHelpText() == "User comment");
    REQUIRE(censorFactory->getCachedCount() == 1);

    REQUIRE(helpLabel->getText() == "-={ abc *** }=-");
    REQUIRE(helpLabel->getText() == "Abc ***");
}

TEST_CASE("InteractiveLabelBuilder adds and removes decorators interactively", "[InteractiveLabelBuilder]") {
    std::istringstream in(
        // addDecorator #1: Single -> Censor("abc")
        "1\n6\nabc\n"
        // addDecorator #2: Cycling -> Capitalize, Decorate, Done
        "3\n1\n5\n0\n"
        // removeDecorator #1: Cycling by type
        "3\n"
        // removeDecorator #2: Single -> Censor("abc")
        "1\n6\nabc\n"
    );
    std::ostringstream out;

    auto rng = std::make_shared<StubRandomGenerator>(std::vector<std::size_t>{0});
    auto censorFactory = std::make_shared<CensorTransformationFactory>();
    InteractiveLabelBuilder builder(in, out, rng, censorFactory);

    std::unique_ptr<Label> label = std::make_unique<SimpleLabel>("abc def");
    label = builder.addDecorator(std::move(label));
    REQUIRE(label->getText() == "*** def");

    label = builder.addDecorator(std::move(label));
    REQUIRE(label->getText() == "*** def");
    REQUIRE(label->getText() == "-={ *** def }=-");

    label = builder.removeDecorator(std::move(label));
    REQUIRE(label->getText() == "*** def");

    label = builder.removeDecorator(std::move(label));
    REQUIRE(label->getText() == "abc def");

    REQUIRE(censorFactory->getCachedCount() == 1);
}

TEST_CASE("InteractiveLabelBuilder validates injected dependencies", "[InteractiveLabelBuilder]") {
    std::istringstream in;
    std::ostringstream out;
    auto rng = std::make_shared<StubRandomGenerator>(std::vector<std::size_t>{0});
    auto censorFactory = std::make_shared<CensorTransformationFactory>();

    SECTION("Null randomGenerator throws") {
        REQUIRE_THROWS_AS(
            InteractiveLabelBuilder(in, out, nullptr, censorFactory),
            std::invalid_argument
        );
    }

    SECTION("Null censorFactory throws") {
        REQUIRE_THROWS_AS(
            InteractiveLabelBuilder(in, out, rng, nullptr),
            std::invalid_argument
        );
    }
}
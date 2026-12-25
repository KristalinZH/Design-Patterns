#include "Labels/Label.hpp"
#include "Labels/LabelPrinter.hpp"
#include "Labels/CustomLabelProxy.hpp"
#include "Decorators/LabelDecoratorBase.hpp"
#include "Decorators/TextTransformationDecorator.hpp"
#include "Transformations/DecorateTransformation.hpp"
#include "Transformations/CapitalizeTransformation.hpp"
#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include <sstream>
#include <memory>
TEST_CASE("CustomLabelProxy reads text lazily on first getText call and caches it", "[CustomLabelProxy]") {
    std::istringstream in("hello world\nunused second line\n");
    std::ostringstream out;

    CustomLabelProxy proxy(in, out);

    REQUIRE(out.str().empty());

    REQUIRE(proxy.getText() == "hello world");
    REQUIRE_FALSE(out.str().empty());

    const std::string outputAfterFirstRead = out.str();

    REQUIRE(proxy.getText() == "hello world");
    REQUIRE(proxy.getText() == "hello world");
    REQUIRE(proxy.getText() == "hello world");
    REQUIRE(out.str() == outputAfterFirstRead);

    std::string remaining;
    REQUIRE(static_cast<bool>(std::getline(in, remaining)));
    REQUIRE(remaining == "unused second line");
}

TEST_CASE("CustomLabelProxy supports timeout and updating text when user accepts", "[CustomLabelProxy]") {
    std::istringstream in("first text\ny\nsecond text\nYES\nthird text\n");
    std::ostringstream out;

    CustomLabelProxy proxy(3, in, out);

    REQUIRE(proxy.getText() == "first text");
    REQUIRE(proxy.getText() == "first text");
    REQUIRE(proxy.getText() == "first text");

    REQUIRE(proxy.getText() == "second text");
    REQUIRE(proxy.getText() == "second text");
    REQUIRE(proxy.getText() == "second text");

    REQUIRE(proxy.getText() == "third text");
}

TEST_CASE("CustomLabelProxy keeps existing text and resets timer when user declines change", "[CustomLabelProxy]") {
    std::istringstream in("original\nn\n\ny\nupdated\n");
    std::ostringstream out;

    CustomLabelProxy proxy(2, in, out);

    REQUIRE(proxy.getText() == "original");
    REQUIRE(proxy.getText() == "original");

    REQUIRE(proxy.getText() == "original");
    REQUIRE(proxy.getText() == "original");

    REQUIRE(proxy.getText() == "original");
    REQUIRE(proxy.getText() == "original");

    REQUIRE(proxy.getText() == "updated");
}

TEST_CASE("CustomLabelProxy with timeout 1 prompts on every call after the first", "[CustomLabelProxy]") {
    std::istringstream in("v1\ny\nv2\nn\ny\nv3\n");
    std::ostringstream out;

    CustomLabelProxy proxy(1, in, out);

    REQUIRE(proxy.getText() == "v1");
    REQUIRE(proxy.getText() == "v2");
    REQUIRE(proxy.getText() == "v2");
    REQUIRE(proxy.getText() == "v3");
}

TEST_CASE("CustomLabelProxy integrates with Decorators, decorator removal, and LabelPrinter", "[CustomLabelProxy]") {
    std::istringstream in("hello\ny\nworld\n");
    std::ostringstream out;

    std::unique_ptr<Label> label = std::make_unique<CustomLabelProxy>(2, in, out);
    label = std::make_unique<TextTransformationDecorator>(
        std::move(label),
        std::make_shared<CapitalizeTransformation>()
    );
    label = std::make_unique<TextTransformationDecorator>(
        std::move(label),
        std::make_shared<DecorateTransformation>()
    );

    REQUIRE(out.str().empty());

    std::ostringstream printOut;
    LabelPrinter::print(*label, printOut);
    REQUIRE(printOut.str() == "Here is a label: -={ Hello }=-\n");

    REQUIRE(label->getText() == "-={ Hello }=-");

    REQUIRE(label->getText() == "-={ World }=-");

    TextTransformationDecorator toRemove(
        std::make_unique<SimpleLabel>(""),
        std::make_shared<DecorateTransformation>()
    );
    label = LabelDecoratorBase::removeDecoratorFrom(std::move(label), toRemove);
    REQUIRE(label->getText() == "World");
}

TEST_CASE("CustomLabelProxy handles empty line input and validates errors", "[CustomLabelProxy]") {
    SECTION("Empty line is accepted as valid empty label text") {
        std::istringstream in("\n");
        std::ostringstream out;

        CustomLabelProxy proxy(in, out);
        REQUIRE(proxy.getText().empty());
    }

    SECTION("Zero timeout throws invalid_argument") {
        std::istringstream in("text\n");
        std::ostringstream out;

        REQUIRE_THROWS_AS(CustomLabelProxy(0, in, out), std::invalid_argument);
    }

    SECTION("EOF on initial read throws runtime_error") {
        std::istringstream in("");
        std::ostringstream out;

        CustomLabelProxy proxy(in, out);
        REQUIRE_THROWS_AS(proxy.getText(), std::runtime_error);
    }

    SECTION("EOF after accepting timeout change throws runtime_error") {
        std::istringstream in("first\ny\n");
        std::ostringstream out;

        CustomLabelProxy proxy(1, in, out);
        REQUIRE(proxy.getText() == "first");
        REQUIRE_THROWS_AS(proxy.getText(), std::runtime_error);
    }
}
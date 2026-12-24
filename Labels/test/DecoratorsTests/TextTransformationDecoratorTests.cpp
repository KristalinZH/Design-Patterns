#include "Labels/Label.hpp"
#include "Labels/RichLabel.hpp"
#include "Labels/SimpleLabel.hpp"
#include "Labels/LabelPrinter.hpp"
#include "Decorators/TextTransformationDecorator.hpp"
#include "Transformations/CensorTransformation.hpp"
#include "Transformations/ReplaceTransformation.hpp"
#include "Transformations/DecorateTransformation.hpp"
#include "Transformations/LeftTrimTransformation.hpp"
#include "Transformations/RightTrimTransformation.hpp"
#include "Transformations/CapitalizeTransformation.hpp"
#include "Transformations/NormalizeSpaceTransformation.hpp"
#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include <sstream>
#include <memory>

TEST_CASE("TextTransformationDecorator applies a single transformation to a label", "[TextTransformationDecorator]") {
    std::unique_ptr<Label> label = std::make_unique<SimpleLabel>("some text");
    label = std::make_unique<TextTransformationDecorator>(
        std::move(label),
        std::make_shared<CapitalizeTransformation>()
    );

    REQUIRE(label->getText() == "Some text");
}

TEST_CASE("TextTransformationDecorator works with RichLabel and LabelPrinter", "[TextTransformationDecorator]") {
    std::unique_ptr<Label> label = std::make_unique<RichLabel>("abc", "blue", "Arial", 12);
    label = std::make_unique<TextTransformationDecorator>(
        std::move(label),
        std::make_shared<DecorateTransformation>()
    );

    std::ostringstream out;
    LabelPrinter::print(*label, out);

    REQUIRE(out.str() == "Here is a label: -={ abc }=-\n");
}

TEST_CASE("Chained TextTransformationDecorators apply in inside-out order", "[TextTransformationDecorator]") {
    SECTION("Capitalize -> Decorate -> Replace(abc, def)") {
        std::unique_ptr<Label> label = std::make_unique<SimpleLabel>("abc def");
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<CapitalizeTransformation>()
        );
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<DecorateTransformation>()
        );
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<ReplaceTransformation>("abc", "def")
        );

        REQUIRE(label->getText() == "-={ Abc def }=-");
    }

    SECTION("Replace(abc, def) -> Capitalize -> Decorate") {
        std::unique_ptr<Label> label = std::make_unique<SimpleLabel>("abc def");
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<ReplaceTransformation>("abc", "def")
        );
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<CapitalizeTransformation>()
        );
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<DecorateTransformation>()
        );

        REQUIRE(label->getText() == "-={ Def def }=-");
    }

    SECTION("Full cleanup pipeline: LeftTrim -> RightTrim -> NormalizeSpace -> Censor -> Capitalize") {
        std::unique_ptr<Label> label = std::make_unique<SimpleLabel>("   hello   bad   world   ");
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<LeftTrimTransformation>()
        );
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<RightTrimTransformation>()
        );
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<NormalizeSpaceTransformation>()
        );
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<CensorTransformation>("bad")
        );
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<CapitalizeTransformation>()
        );

        REQUIRE(label->getText() == "Hello *** world");
    }
}

TEST_CASE("TextTransformationDecorator validates constructor arguments", "[TextTransformationDecorator]") {
    SECTION("Null subject throws") {
        REQUIRE_THROWS_AS(
            TextTransformationDecorator(nullptr, std::make_shared<CapitalizeTransformation>()),
            std::invalid_argument
        );
    }

    SECTION("Null transformation throws") {
        REQUIRE_THROWS_AS(
            TextTransformationDecorator(std::make_unique<SimpleLabel>("text"), nullptr),
            std::invalid_argument
        );
    }
}
#include "Labels/Label.hpp"
#include "Labels/SimpleLabel.hpp"
#include "Transformations/CensorTransformation.hpp"
#include "Transformations/DecorateTransformation.hpp"
#include "Transformations/CapitalizeTransformation.hpp"
#include "Decorators/TextTransformationDecorator.hpp"
#include "Decorators/CyclingTransformationsDecorator.hpp"
#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include <memory>
#include <vector>


TEST_CASE("CyclingTransformationsDecorator cycles through transformations in order and wraps around", "[CyclingTransformationsDecorator]") {
    std::unique_ptr<Label> label = std::make_unique<CyclingTransformationsDecorator>(
        std::make_unique<SimpleLabel>("abc def"),
        std::vector<std::shared_ptr<const TextTransformation>>{
            std::make_shared<CapitalizeTransformation>(),
            std::make_shared<DecorateTransformation>(),
            std::make_shared<CensorTransformation>("abc")
        }
    );

    REQUIRE(label->getText() == "Abc def");
    REQUIRE(label->getText() == "-={ abc def }=-");
    REQUIRE(label->getText() == "*** def");
    REQUIRE(label->getText() == "Abc def");
    REQUIRE(label->getText() == "-={ abc def }=-");
}

TEST_CASE("CyclingTransformationsDecorator handles empty and single-element lists", "[CyclingTransformationsDecorator]") {
    SECTION("Empty list leaves text unchanged") {
        std::unique_ptr<Label> label = std::make_unique<CyclingTransformationsDecorator>(
            std::make_unique<SimpleLabel>("abc"),
            std::vector<std::shared_ptr<const TextTransformation>>{}
        );

        REQUIRE(label->getText() == "abc");
        REQUIRE(label->getText() == "abc");
    }

    SECTION("Single transformation applies on every call") {
        std::unique_ptr<Label> label = std::make_unique<CyclingTransformationsDecorator>(
            std::make_unique<SimpleLabel>("abc"),
            std::vector<std::shared_ptr<const TextTransformation>>{
                std::make_shared<CapitalizeTransformation>()
            }
        );

        REQUIRE(label->getText() == "Abc");
        REQUIRE(label->getText() == "Abc");
    }
}

TEST_CASE("CyclingTransformationsDecorator works when chained with other decorators", "[CyclingTransformationsDecorator]") {
    std::unique_ptr<Label> label = std::make_unique<SimpleLabel>("abc");
    label = std::make_unique<CyclingTransformationsDecorator>(
        std::move(label),
        std::vector<std::shared_ptr<const TextTransformation>>{
            std::make_shared<CapitalizeTransformation>(),
            std::make_shared<CensorTransformation>("abc")
        }
    );
    label = std::make_unique<TextTransformationDecorator>(
        std::move(label),
        std::make_shared<DecorateTransformation>()
    );

    REQUIRE(label->getText() == "-={ Abc }=-");
    REQUIRE(label->getText() == "-={ *** }=-");
    REQUIRE(label->getText() == "-={ Abc }=-");
}

TEST_CASE("CyclingTransformationsDecorator validates constructor arguments", "[CyclingTransformationsDecorator]") {
    SECTION("Null subject throws") {
        REQUIRE_THROWS_AS(
            CyclingTransformationsDecorator(nullptr, {}),
            std::invalid_argument
        );
    }

    SECTION("Null element inside transformations list throws") {
        REQUIRE_THROWS_AS(
            CyclingTransformationsDecorator(
                std::make_unique<SimpleLabel>("abc"),
                {nullptr}
            ),
            std::invalid_argument
        );
    }
}
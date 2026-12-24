#include "Labels/Label.hpp"
#include "Labels/SimpleLabel.hpp"
#include "Decorators/LabelDecoratorBase.hpp"
#include "Decorators/TextTransformationDecorator.hpp"
#include "Decorators/RandomTransformationDecorator.hpp"
#include "Decorators/CyclingTransformationsDecorator.hpp"
#include "RandomGenerators/Mt19937RandomGenerator.hpp"
#include "Transformations/CensorTransformation.hpp"
#include "Transformations/ReplaceTransformation.hpp"
#include "Transformations/DecorateTransformation.hpp"
#include "Transformations/LeftTrimTransformation.hpp"
#include "Transformations/CapitalizeTransformation.hpp"
#include <catch2/catch_test_macros.hpp>
#include <memory>
#include <vector>
TEST_CASE("Removing the only decorator restores the underlying label", "[DecoratorRemoval]") {
    std::unique_ptr<Label> label = std::make_unique<TextTransformationDecorator>(
        std::make_unique<SimpleLabel>("hello"),
        std::make_shared<DecorateTransformation>()
    );
    REQUIRE(label->getText() == "-={ hello }=-");

    TextTransformationDecorator toRemove(
        std::make_unique<SimpleLabel>(""),
        std::make_shared<DecorateTransformation>()
    );
    label = LabelDecoratorBase::removeDecoratorFrom(std::move(label), toRemove);

    REQUIRE(label != nullptr);
    REQUIRE(label->getText() == "hello");
}

TEST_CASE("Removing decorators from top, middle, and bottom of a chain", "[DecoratorRemoval]") {
    auto buildChain = []() {
        std::unique_ptr<Label> label = std::make_unique<SimpleLabel>("  abc");
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<LeftTrimTransformation>()
        );
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<CapitalizeTransformation>()
        );
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<DecorateTransformation>()
        );
        return label;
    };

    SECTION("Remove outermost decorator") {
        auto label = buildChain();
        REQUIRE(label->getText() == "-={ Abc }=-");

        TextTransformationDecorator toRemove(
            std::make_unique<SimpleLabel>(""),
            std::make_shared<DecorateTransformation>()
        );
        label = LabelDecoratorBase::removeDecoratorFrom(std::move(label), toRemove);

        REQUIRE(label->getText() == "Abc");
    }

    SECTION("Remove middle decorator") {
        auto label = buildChain();

        TextTransformationDecorator toRemove(
            std::make_unique<SimpleLabel>(""),
            std::make_shared<CapitalizeTransformation>()
        );
        label = LabelDecoratorBase::removeDecoratorFrom(std::move(label), toRemove);

        REQUIRE(label->getText() == "-={ abc }=-");
    }

    SECTION("Remove innermost decorator") {
        auto label = buildChain();

        TextTransformationDecorator toRemove(
            std::make_unique<SimpleLabel>(""),
            std::make_shared<LeftTrimTransformation>()
        );
        label = LabelDecoratorBase::removeDecoratorFrom(std::move(label), toRemove);

        REQUIRE(label->getText() == "-={   abc }=-");
    }
}

TEST_CASE("Removing distinguishes multiple decorators of the same class by their properties", "[DecoratorRemoval]") {
    SECTION("Two Censor decorators for different words") {
        std::unique_ptr<Label> label = std::make_unique<SimpleLabel>("abcd efgh ijkl mnop");
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<CensorTransformation>("abcd")
        );
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<CensorTransformation>("mnop")
        );

        REQUIRE(label->getText() == "**** efgh ijkl ****");

        TextTransformationDecorator toRemove(
            std::make_unique<SimpleLabel>(""),
            std::make_shared<CensorTransformation>("abcd")
        );
        label = LabelDecoratorBase::removeDecoratorFrom(std::move(label), toRemove);

        REQUIRE(label->getText() == "abcd efgh ijkl ****");
    }

    SECTION("Two Replace decorators with different arguments") {
        std::unique_ptr<Label> label = std::make_unique<SimpleLabel>("cat dog");
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<ReplaceTransformation>("cat", "fox")
        );
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<ReplaceTransformation>("dog", "wolf")
        );

        REQUIRE(label->getText() == "fox wolf");

        TextTransformationDecorator toRemove(
            std::make_unique<SimpleLabel>(""),
            std::make_shared<ReplaceTransformation>("dog", "wolf")
        );
        label = LabelDecoratorBase::removeDecoratorFrom(std::move(label), toRemove);

        REQUIRE(label->getText() == "fox dog");
    }
}

TEST_CASE("Removing duplicate decorators removes only the first occurrence", "[DecoratorRemoval]") {
    std::unique_ptr<Label> label = std::make_unique<SimpleLabel>("x");
    label = std::make_unique<TextTransformationDecorator>(
        std::move(label),
        std::make_shared<DecorateTransformation>()
    );
    label = std::make_unique<TextTransformationDecorator>(
        std::move(label),
        std::make_shared<DecorateTransformation>()
    );

    REQUIRE(label->getText() == "-={ -={ x }=- }=-");

    TextTransformationDecorator toRemove(
        std::make_unique<SimpleLabel>(""),
        std::make_shared<DecorateTransformation>()
    );
    label = LabelDecoratorBase::removeDecoratorFrom(std::move(label), toRemove);

    REQUIRE(label->getText() == "-={ x }=-");
}

TEST_CASE("Removing Random and Cycling decorators ignores runtime state", "[DecoratorRemoval]") {
    const std::vector<std::shared_ptr<const TextTransformation>> list = {
        std::make_shared<CapitalizeTransformation>(),
        std::make_shared<DecorateTransformation>()
    };

    SECTION("Cycling decorator can be removed even after advancing its index") {
        std::unique_ptr<Label> label = std::make_unique<CyclingTransformationsDecorator>(
            std::make_unique<SimpleLabel>("abc"),
            list
        );
        REQUIRE(label->getText() == "Abc"); // currentIndex is now 1

        CyclingTransformationsDecorator toRemove(
            std::make_unique<SimpleLabel>(""),
            list
        );
        label = LabelDecoratorBase::removeDecoratorFrom(std::move(label), toRemove);

        REQUIRE(label->getText() == "abc");
    }

    SECTION("Random decorator equality ignores RNG instance and does not match Cycling") {
        RandomTransformationDecorator random1(
            std::make_unique<SimpleLabel>("a"),
            list,
            std::make_shared<Mt19937RandomGenerator>(1)
        );
        RandomTransformationDecorator random2(
            std::make_unique<SimpleLabel>("b"),
            list,
            std::make_shared<Mt19937RandomGenerator>(999)
        );
        CyclingTransformationsDecorator cycling(
            std::make_unique<SimpleLabel>("a"),
            list
        );

        REQUIRE(random1.equals(random2));
        REQUIRE_FALSE(random1.equals(cycling));
    }
}

TEST_CASE("removeDecoratorByTypeFrom and removeDecoratorIf work cleanly", "[DecoratorRemoval]") {
    SECTION("Remove by concrete decorator type") {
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

        label = LabelDecoratorBase::removeDecoratorByTypeFrom<CyclingTransformationsDecorator>(
            std::move(label)
        );

        REQUIRE(label->getText() == "-={ abc }=-");
    }

    SECTION("Remove via predicate without constructing a dummy label") {
        std::unique_ptr<Label> label = std::make_unique<SimpleLabel>("abc def");
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<CensorTransformation>("abc")
        );
        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<DecorateTransformation>()
        );

        const CensorTransformation target("abc");
        label = LabelDecoratorBase::removeDecoratorIf(
            std::move(label),
            [&target](const LabelDecoratorBase& decorator) {
                const auto* textDecorator = dynamic_cast<const TextTransformationDecorator*>(&decorator);
                return textDecorator != nullptr && textDecorator->getTransformation().equals(target);
            }
        );

        REQUIRE(label->getText() == "-={ abc def }=-");
    }
}

TEST_CASE("Removing handles edge cases and dynamic add-remove-add lifecycle", "[DecoratorRemoval]") {
    TextTransformationDecorator toRemove(
        std::make_unique<SimpleLabel>(""),
        std::make_shared<CapitalizeTransformation>()
    );

    SECTION("Null label returns null") {
        std::unique_ptr<Label> label = nullptr;
        label = LabelDecoratorBase::removeDecoratorFrom(std::move(label), toRemove);
        REQUIRE(label == nullptr);
    }

    SECTION("Undecorated label is returned unchanged") {
        std::unique_ptr<Label> label = std::make_unique<SimpleLabel>("plain");
        label = LabelDecoratorBase::removeDecoratorFrom(std::move(label), toRemove);
        REQUIRE(label->getText() == "plain");
    }

    SECTION("Absent decorator leaves chain unchanged") {
        std::unique_ptr<Label> label = std::make_unique<TextTransformationDecorator>(
            std::make_unique<SimpleLabel>("plain"),
            std::make_shared<DecorateTransformation>()
        );
        label = LabelDecoratorBase::removeDecoratorFrom(std::move(label), toRemove);
        REQUIRE(label->getText() == "-={ plain }=-");
    }

    SECTION("Decorators can be added, removed, and added again at runtime") {
        std::unique_ptr<Label> label = std::make_unique<SimpleLabel>("hello");
        REQUIRE(label->getText() == "hello");

        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<CapitalizeTransformation>()
        );
        REQUIRE(label->getText() == "Hello");

        label = LabelDecoratorBase::removeDecoratorFrom(std::move(label), toRemove);
        REQUIRE(label->getText() == "hello");

        label = std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::make_shared<DecorateTransformation>()
        );
        REQUIRE(label->getText() == "-={ hello }=-");
    }
}
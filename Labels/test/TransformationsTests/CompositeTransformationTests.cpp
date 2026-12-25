#include "Labels/Label.hpp"
#include "Labels/SimpleLabel.hpp"
#include "Decorators/LabelDecoratorBase.hpp"
#include "Decorators/TextTransformationDecorator.hpp"
#include "Decorators/CyclingTransformationsDecorator.hpp"
#include "Transformations/CapitalizeTransformation.hpp"
#include "Transformations/CensorTransformation.hpp"
#include "Transformations/ReplaceTransformation.hpp"
#include "Transformations/DecorateTransformation.hpp"
#include "Transformations/LeftTrimTransformation.hpp"
#include "Transformations/RightTrimTransformation.hpp"
#include "Transformations/CompositeTransformation.hpp"
#include "Transformations/NormalizeSpaceTransformation.hpp"
#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include <memory>
#include <vector>

TEST_CASE("CompositeTransformation applies transformations strictly in order", "[CompositeTransformation]") {
    SECTION("Spec example 1: Capitalize -> Decorate -> Replace(abc, def)") {
        CompositeTransformation composite(std::vector<std::shared_ptr<const TextTransformation>>{
            std::make_shared<CapitalizeTransformation>(),
            std::make_shared<DecorateTransformation>(),
            std::make_shared<ReplaceTransformation>("abc", "def")
        });

        REQUIRE(composite.transform("abc def") == "-={ Abc def }=-");
    }

    SECTION("Spec example 2: Replace(abc, def) -> Capitalize -> Decorate") {
        CompositeTransformation composite(std::vector<std::shared_ptr<const TextTransformation>>{
            std::make_shared<ReplaceTransformation>("abc", "def"),
            std::make_shared<CapitalizeTransformation>(),
            std::make_shared<DecorateTransformation>()
        });

        REQUIRE(composite.transform("abc def") == "-={ Def def }=-");
    }
}

TEST_CASE("CompositeTransformation handles zero, one, and incrementally added transformations", "[CompositeTransformation]") {
    SECTION("Empty composite leaves text unchanged") {
        CompositeTransformation empty;
        REQUIRE(empty.getTransformations().empty());
        REQUIRE(empty.transform("some text") == "some text");
    }

    SECTION("Single transformation") {
        CompositeTransformation single(std::vector<std::shared_ptr<const TextTransformation>>{
            std::make_shared<CapitalizeTransformation>()
        });
        REQUIRE(single.transform("hello") == "Hello");
    }

    SECTION("Incremental building with add()") {
        CompositeTransformation composite;
        composite.add(std::make_shared<LeftTrimTransformation>());
        composite.add(std::make_shared<RightTrimTransformation>());
        composite.add(std::make_shared<NormalizeSpaceTransformation>());
        composite.add(std::make_shared<CapitalizeTransformation>());

        REQUIRE(composite.getTransformations().size() == 4);
        REQUIRE(composite.transform("   hello    world   ") == "Hello world");
    }
}

TEST_CASE("CompositeTransformation matches chained decorators and supports nesting", "[CompositeTransformation]") {
    SECTION("Single decorator with Composite matches chained simple decorators") {
        auto composite = std::make_shared<CompositeTransformation>(
            std::vector<std::shared_ptr<const TextTransformation>>{
                std::make_shared<ReplaceTransformation>("abc", "def"),
                std::make_shared<CapitalizeTransformation>(),
                std::make_shared<DecorateTransformation>()
            }
        );

        std::unique_ptr<Label> compositeLabel = std::make_unique<TextTransformationDecorator>(
            std::make_unique<SimpleLabel>("abc def"),
            composite
        );

        std::unique_ptr<Label> chainedLabel = std::make_unique<SimpleLabel>("abc def");
        chainedLabel = std::make_unique<TextTransformationDecorator>(
            std::move(chainedLabel),
            std::make_shared<ReplaceTransformation>("abc", "def")
        );
        chainedLabel = std::make_unique<TextTransformationDecorator>(
            std::move(chainedLabel),
            std::make_shared<CapitalizeTransformation>()
        );
        chainedLabel = std::make_unique<TextTransformationDecorator>(
            std::move(chainedLabel),
            std::make_shared<DecorateTransformation>()
        );

        REQUIRE(compositeLabel->getText() == chainedLabel->getText());
        REQUIRE(compositeLabel->getText() == "-={ Def def }=-");
    }

    SECTION("Nested CompositeTransformation inside another CompositeTransformation") {
        auto cleanup = std::make_shared<CompositeTransformation>(
            std::vector<std::shared_ptr<const TextTransformation>>{
                std::make_shared<LeftTrimTransformation>(),
                std::make_shared<RightTrimTransformation>(),
                std::make_shared<NormalizeSpaceTransformation>()
            }
        );

        CompositeTransformation fullPipeline(std::vector<std::shared_ptr<const TextTransformation>>{
            cleanup,
            std::make_shared<CensorTransformation>("bad"),
            std::make_shared<CapitalizeTransformation>(),
            std::make_shared<DecorateTransformation>()
        });

        REQUIRE(fullPipeline.transform("  this   is   bad  ") == "-={ This is *** }=-");
    }

    SECTION("CompositeTransformation works as a single strategy inside CyclingTransformationsDecorator") {
        auto fancyStyle = std::make_shared<CompositeTransformation>(
            std::vector<std::shared_ptr<const TextTransformation>>{
                std::make_shared<CapitalizeTransformation>(),
                std::make_shared<DecorateTransformation>()
            }
        );

        std::unique_ptr<Label> label = std::make_unique<CyclingTransformationsDecorator>(
            std::make_unique<SimpleLabel>("abc"),
            std::vector<std::shared_ptr<const TextTransformation>>{
                fancyStyle,
                std::make_shared<CensorTransformation>("abc")
            }
        );

        REQUIRE(label->getText() == "-={ Abc }=-");
        REQUIRE(label->getText() == "***");
        REQUIRE(label->getText() == "-={ Abc }=-");
    }
}

TEST_CASE("CompositeTransformation equality and decorator removal", "[CompositeTransformation]") {
    auto c1 = std::make_shared<CompositeTransformation>(
        std::vector<std::shared_ptr<const TextTransformation>>{
            std::make_shared<CapitalizeTransformation>(),
            std::make_shared<DecorateTransformation>()
        }
    );
    auto c2 = std::make_shared<CompositeTransformation>(
        std::vector<std::shared_ptr<const TextTransformation>>{
            std::make_shared<CapitalizeTransformation>(),
            std::make_shared<DecorateTransformation>()
        }
    );
    auto reversed = std::make_shared<CompositeTransformation>(
        std::vector<std::shared_ptr<const TextTransformation>>{
            std::make_shared<DecorateTransformation>(),
            std::make_shared<CapitalizeTransformation>()
        }
    );
    auto singleCap = std::make_shared<CapitalizeTransformation>();
    auto compositeOfSingleCap = std::make_shared<CompositeTransformation>(
        std::vector<std::shared_ptr<const TextTransformation>>{singleCap}
    );

    REQUIRE(c1->equals(*c2));
    REQUIRE_FALSE(c1->equals(*reversed));
    REQUIRE_FALSE(compositeOfSingleCap->equals(*singleCap));

    std::unique_ptr<Label> label = std::make_unique<TextTransformationDecorator>(
        std::make_unique<SimpleLabel>("hello"),
        c1
    );
    REQUIRE(label->getText() == "-={ Hello }=-");

    TextTransformationDecorator toRemove(std::make_unique<SimpleLabel>(""), c2);
    label = LabelDecoratorBase::removeDecoratorFrom(std::move(label), toRemove);
    REQUIRE(label->getText() == "hello");
}

TEST_CASE("CompositeTransformation validates inputs", "[CompositeTransformation]") {
    SECTION("Null element in constructor throws") {
        REQUIRE_THROWS_AS(
            CompositeTransformation(std::vector<std::shared_ptr<const TextTransformation>>{
                std::make_shared<CapitalizeTransformation>(),
                nullptr
            }),
            std::invalid_argument
        );
    }

    SECTION("Null element in add() throws") {
        CompositeTransformation composite;
        REQUIRE_THROWS_AS(composite.add(nullptr), std::invalid_argument);
    }

    SECTION("Adding composite to itself throws") {
        auto composite = std::make_shared<CompositeTransformation>();
        REQUIRE_THROWS_AS(composite->add(composite), std::invalid_argument);
    }
}
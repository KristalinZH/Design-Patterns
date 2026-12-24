#include "Labels/Label.hpp"
#include "Labels/SimpleLabel.hpp"
#include "RandomGenerators/RandomGenerator.hpp"
#include "Decorators/TextTransformationDecorator.hpp"
#include "Decorators/RandomTransformationDecorator.hpp"
#include "Transformations/CensorTransformation.hpp"
#include "Transformations/ReplaceTransformation.hpp"
#include "Transformations/DecorateTransformation.hpp"
#include "Transformations/CapitalizeTransformation.hpp"
#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include <cstddef>
#include <memory>
#include <vector>

namespace {

class StubRandomGenerator final : public RandomGenerator {
public:
    explicit StubRandomGenerator(std::vector<std::size_t> sequence)
        : sequence(std::move(sequence)) {}

    std::size_t nextIndex(std::size_t bound) override {
        observedBounds.push_back(bound);
        const std::size_t value = sequence[cursor % sequence.size()];
        ++cursor;
        return value;
    }

    const std::vector<std::size_t>& getObservedBounds() const {
        return observedBounds;
    }

private:
    std::vector<std::size_t> sequence;
    std::size_t cursor = 0;
    std::vector<std::size_t> observedBounds;
};

}

TEST_CASE("RandomTransformationDecorator selects a transformation on every getText call", "[RandomTransformationDecorator]") {
    auto stubRng = std::make_shared<StubRandomGenerator>(std::vector<std::size_t>{2, 0, 1, 0});

    std::vector<std::shared_ptr<const TextTransformation>> transformations = {
        std::make_shared<CapitalizeTransformation>(),
        std::make_shared<DecorateTransformation>(),
        std::make_shared<CensorTransformation>("abc")
    };

    std::unique_ptr<Label> label = std::make_unique<RandomTransformationDecorator>(
        std::make_unique<SimpleLabel>("abc def"),
        transformations,
        stubRng
    );

    REQUIRE(label->getText() == "*** def");
    REQUIRE(label->getText() == "Abc def");
    REQUIRE(label->getText() == "-={ abc def }=-");
    REQUIRE(label->getText() == "Abc def");

    REQUIRE(stubRng->getObservedBounds() == std::vector<std::size_t>{3, 3, 3, 3});
}

TEST_CASE("RandomTransformationDecorator handles empty transformation list", "[RandomTransformationDecorator]") {
    auto stubRng = std::make_shared<StubRandomGenerator>(std::vector<std::size_t>{0});

    std::unique_ptr<Label> label = std::make_unique<RandomTransformationDecorator>(
        std::make_unique<SimpleLabel>("unchanged"),
        std::vector<std::shared_ptr<const TextTransformation>>{},
        stubRng
    );

    REQUIRE(label->getText() == "unchanged");
    REQUIRE(stubRng->getObservedBounds().empty());
}

TEST_CASE("RandomTransformationDecorator works when chained with other decorators", "[RandomTransformationDecorator]") {
    auto stubRng = std::make_shared<StubRandomGenerator>(std::vector<std::size_t>{0, 1});

    std::unique_ptr<Label> label = std::make_unique<SimpleLabel>("abc");
    label = std::make_unique<RandomTransformationDecorator>(
        std::move(label),
        std::vector<std::shared_ptr<const TextTransformation>>{
            std::make_shared<CapitalizeTransformation>(),
            std::make_shared<ReplaceTransformation>("abc", "xyz")
        },
        stubRng
    );
    label = std::make_unique<TextTransformationDecorator>(
        std::move(label),
        std::make_shared<DecorateTransformation>()
    );

    REQUIRE(label->getText() == "-={ Abc }=-");
    REQUIRE(label->getText() == "-={ xyz }=-");
}

TEST_CASE("RandomTransformationDecorator default constructor uses a working RNG", "[RandomTransformationDecorator]") {
    std::unique_ptr<Label> label = std::make_unique<RandomTransformationDecorator>(
        std::make_unique<SimpleLabel>("abc"),
        std::vector<std::shared_ptr<const TextTransformation>>{
            std::make_shared<CapitalizeTransformation>(),
            std::make_shared<DecorateTransformation>()
        }
    );

    const std::string result = label->getText();
    REQUIRE((result == "Abc" || result == "-={ abc }=-"));
}

TEST_CASE("RandomTransformationDecorator validates constructor arguments", "[RandomTransformationDecorator]") {
    const std::vector<std::shared_ptr<const TextTransformation>> validList = {
        std::make_shared<CapitalizeTransformation>()
    };

    SECTION("Null subject throws") {
        REQUIRE_THROWS_AS(
            RandomTransformationDecorator(nullptr, validList),
            std::invalid_argument
        );
    }

    SECTION("Null RNG throws") {
        REQUIRE_THROWS_AS(
            RandomTransformationDecorator(std::make_unique<SimpleLabel>("abc"), validList, nullptr),
            std::invalid_argument
        );
    }

    SECTION("Null element inside transformations list throws") {
        REQUIRE_THROWS_AS(
            RandomTransformationDecorator(
                std::make_unique<SimpleLabel>("abc"),
                {std::make_shared<CapitalizeTransformation>(), nullptr}
            ),
            std::invalid_argument
        );
    }
}
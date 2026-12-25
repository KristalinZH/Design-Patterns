#include "App/LabelApplication.hpp"
#include "App/InteractiveLabelBuilder.hpp"
#include "RandomGenerators/RandomGenerator.hpp"
#include "Factories/CensorTransformationFactory.hpp"
#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include <sstream>
#include <cstddef>
#include <memory>
#include <string>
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

TEST_CASE("LabelApplication runs an end-to-end interactive session", "[LabelApplication]") {
    std::istringstream in(
        // 1. Create SimpleLabel "bad cat" with Censor("bad")
        "1\n"
        "1\nbad cat\n"
        "1\n6\nbad\n"
        "0\n"
        "n\n"
        // 2. Print label #1
        "2\n1\n"
        // 3. Add Decorate decorator to label #1
        "3\n1\n1\n5\n"
        // 4. Print label #1 again
        "2\n1\n"
        // 5. Remove Censor("bad") from label #1
        "4\n1\n1\n6\nbad\n"
        // 6. Print label #1 again
        "2\n1\n"
        // 7. Create RichLabel with HelpLabel
        "1\n"
        "2\nHello\nblue\nArial\n12\n"
        "0\n"
        "y\nGreeting info\n"
        // 8. Print label #2 (with help text)
        "2\n2\n"
        // 9. Show flyweight censor cache count
        "5\n"
        // 10. Exit
        "0\n"
    );
    std::ostringstream out;

    auto rng = std::make_shared<StubRandomGenerator>(std::vector<std::size_t>{0});
    auto censorFactory = std::make_shared<CensorTransformationFactory>();
    InteractiveLabelBuilder builder(in, out, rng, censorFactory);
    LabelApplication app(builder, censorFactory, in, out);

    app.run();

    const std::string output = out.str();
    REQUIRE(output.find("Here is a label: *** cat\n") != std::string::npos);
    REQUIRE(output.find("Here is a label: -={ *** cat }=-\n") != std::string::npos);
    REQUIRE(output.find("Here is a label: -={ bad cat }=-\n") != std::string::npos);
    REQUIRE(
        output.find(
            "Here is a label: Hello\n"
            "Some help information about this label: Greeting info\n"
        ) != std::string::npos
    );
    REQUIRE(output.find("Cached flyweight censor transformations: 1\n") != std::string::npos);
}

TEST_CASE("LabelApplication handles empty list and HelpLabel decorator modification safely", "[LabelApplication]") {
    std::istringstream in(
        // Try printing with no labels
        "2\n"
        // Create a HelpLabel
        "1\n1\nPlain\n0\ny\nHelp info\n"
        // Try adding a decorator to the HelpLabel
        "3\n1\n"
        // Exit
        "0\n"
    );
    std::ostringstream out;

    auto rng = std::make_shared<StubRandomGenerator>(std::vector<std::size_t>{0});
    auto censorFactory = std::make_shared<CensorTransformationFactory>();
    InteractiveLabelBuilder builder(in, out, rng, censorFactory);
    LabelApplication app(builder, censorFactory, in, out);

    app.run();

    const std::string output = out.str();
    REQUIRE(output.find("No labels created yet.\n") != std::string::npos);
    REQUIRE(output.find("Cannot add decorators to a HelpLabel after wrapping.\n") != std::string::npos);
}

TEST_CASE("LabelApplication rejects null censorFactory", "[LabelApplication]") {
    std::istringstream in;
    std::ostringstream out;
    auto rng = std::make_shared<StubRandomGenerator>(std::vector<std::size_t>{0});
    auto censorFactory = std::make_shared<CensorTransformationFactory>();
    InteractiveLabelBuilder builder(in, out, rng, censorFactory);

    REQUIRE_THROWS_AS(LabelApplication(builder, nullptr, in, out), std::invalid_argument);
}
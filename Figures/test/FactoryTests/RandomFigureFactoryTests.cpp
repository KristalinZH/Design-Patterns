#include <map>
#include <cmath>
#include <limits>
#include <memory>
#include <string>
#include <vector>
#include <cstddef>
#include <sstream>
#include <utility>
#include <stdexcept>

#include "Figure.hpp"
#include "FigureCatalog.hpp"
#include "BuiltinFigures.hpp"
#include "RandomGenerator.hpp"
#include "catch2/catch_all.hpp"
#include "RandomFigureFactory.hpp"

namespace {
struct ParsedFigure {
    std::string type;
    std::vector<double> dimensions;
};

ParsedFigure parse_figure(const Figure& figure) {
    std::istringstream input(figure.to_string());
    ParsedFigure parsed;

    REQUIRE(static_cast<bool>(input >> parsed.type));

    double value = 0.0;
    while (input >> value) {
        parsed.dimensions.push_back(value);
    }

    REQUIRE(input.eof());
    return parsed;
}

class FakeRandomGenerator : public RandomGenerator {
public:
    FakeRandomGenerator(
        std::vector<std::size_t> _indices,
        std::vector<double> _doubles
    )
        : indices(std::move(_indices)),
          doubles(std::move(_doubles)) {}

    std::size_t next_index(std::size_t) override {
        if (index_pos >= indices.size()) {
            throw std::logic_error("FakeRandomGenerator ran out of scripted indices");
        }
        return indices[index_pos++];
    }

    double next_double(double, double) override {
        if (double_pos >= doubles.size()) {
            throw std::logic_error("FakeRandomGenerator ran out of scripted doubles");
        }
        return doubles[double_pos++];
    }

    std::size_t index_calls() const { return index_pos; }
    std::size_t double_calls() const { return double_pos; }

private:
    std::vector<std::size_t> indices;
    std::vector<double> doubles;
    std::size_t index_pos = 0;
    std::size_t double_pos = 0;
};

class DummyOneParam : public Figure {
public:
    explicit DummyOneParam(double _a) : a(_a) {}

    double perimeter() const override { return a; }

    std::unique_ptr<Figure> clone() const override {
        return std::make_unique<DummyOneParam>(*this);
    }

    std::string to_string() const override {
        std::ostringstream out;
        out << "one " << a;
        return out.str();
    }

private:
    double a;
};

class DummyTwoParam : public Figure {
public:
    DummyTwoParam(double _a, double _b) : a(_a), b(_b) {}

    double perimeter() const override { return a + b; }

    std::unique_ptr<Figure> clone() const override {
        return std::make_unique<DummyTwoParam>(*this);
    }

    std::string to_string() const override {
        std::ostringstream out;
        out << "two " << a << ' ' << b;
        return out.str();
    }

private:
    double a;
    double b;
};

// Requires a < b; used to deterministically test rejection sampling.
class OrderedPairFigure : public Figure {
public:
    OrderedPairFigure(double _a, double _b) : a(_a), b(_b) {
        if (a >= b) {
            throw std::invalid_argument("First parameter must be strictly less than second");
        }
    }

    double perimeter() const override { return a + b; }

    std::unique_ptr<Figure> clone() const override {
        return std::make_unique<OrderedPairFigure>(*this);
    }

    std::string to_string() const override {
        std::ostringstream out;
        out << "ordered " << a << ' ' << b;
        return out.str();
    }

private:
    double a;
    double b;
};
}  // namespace

// ==================== Layer 1: Deterministic unit tests ====================

TEST_CASE("RandomFigureFactory validates constructor arguments", "[RandomFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();

    SECTION("Rejects null generator") {
        REQUIRE_THROWS_AS(
            RandomFigureFactory(catalog, nullptr),
            std::invalid_argument
        );
    }

    SECTION("Rejects non-positive minimum dimension") {
        REQUIRE_THROWS_AS(RandomFigureFactory(catalog, 0.0, 10.0), std::invalid_argument);
        REQUIRE_THROWS_AS(RandomFigureFactory(catalog, -5.0, 10.0), std::invalid_argument);
    }

    SECTION("Rejects min greater than max") {
        REQUIRE_THROWS_AS(RandomFigureFactory(catalog, 20.0, 10.0), std::invalid_argument);
    }

    SECTION("Rejects non-finite bounds") {
        const double inf = std::numeric_limits<double>::infinity();
        const double nan = std::numeric_limits<double>::quiet_NaN();

        REQUIRE_THROWS_AS(RandomFigureFactory(catalog, 1.0, inf), std::invalid_argument);
        REQUIRE_THROWS_AS(RandomFigureFactory(catalog, nan, 10.0), std::invalid_argument);
        REQUIRE_THROWS_AS(RandomFigureFactory(catalog, 1.0, nan), std::invalid_argument);
    }

    SECTION("Rejects zero max attempts") {
        REQUIRE_THROWS_AS(
            RandomFigureFactory(catalog, 1.0, 10.0, 42u, 0),
            std::invalid_argument
        );
    }
}

TEST_CASE("RandomFigureFactory throws on empty catalog", "[RandomFigureFactory]") {
    const FigureCatalog empty_catalog;
    RandomFigureFactory factory(empty_catalog, 1.0, 10.0, 42u);

    REQUIRE_THROWS_AS(factory.create(), std::runtime_error);
}

TEST_CASE("RandomFigureFactory selects types and parameters deterministically", "[RandomFigureFactory]") {
    FigureCatalog catalog;
    // Alphabetical order in std::map: index 0 -> "one", index 1 -> "two"
    catalog.register_figure<DummyOneParam, 1>("one");
    catalog.register_figure<DummyTwoParam, 2>("two");

    auto fake = std::make_unique<FakeRandomGenerator>(
        std::vector<std::size_t>{1, 0},
        std::vector<double>{3.5, 7.5, 9.0}
    );

    RandomFigureFactory factory(catalog, std::move(fake), 1.0, 10.0);

    auto first = factory.create();
    REQUIRE(first->to_string() == "two 3.5 7.5");
    REQUIRE(first->perimeter() == Catch::Approx(11.0));

    auto second = factory.create();
    REQUIRE(second->to_string() == "one 9");
    REQUIRE(second->perimeter() == Catch::Approx(9.0));
}

TEST_CASE("RandomFigureFactory retries the same type on invalid parameters", "[RandomFigureFactory]") {
    FigureCatalog catalog;
    catalog.register_figure<OrderedPairFigure, 2>("ordered");
    catalog.register_figure<DummyOneParam, 1>("other");

    // Alphabetical order: index 0 -> "ordered", index 1 -> "other"
    // Two invalid pairs (5 >= 2, 4 >= 4), followed by a valid pair (2 < 8).
    // Only ONE index is scripted, proving the factory keeps retrying the same type.
    auto fake = std::make_unique<FakeRandomGenerator>(
        std::vector<std::size_t>{0},
        std::vector<double>{5.0, 2.0, 4.0, 4.0, 2.0, 8.0}
    );
    const FakeRandomGenerator* fake_observer = fake.get();

    RandomFigureFactory factory(catalog, std::move(fake), 1.0, 10.0, 5);

    auto figure = factory.create();
    REQUIRE(figure->to_string() == "ordered 2 8");
    REQUIRE(fake_observer->index_calls() == 1);
    REQUIRE(fake_observer->double_calls() == 6);
}

TEST_CASE("RandomFigureFactory throws after exhausting max attempts", "[RandomFigureFactory]") {
    FigureCatalog catalog;
    catalog.register_figure<OrderedPairFigure, 2>("ordered");

    auto fake = std::make_unique<FakeRandomGenerator>(
        std::vector<std::size_t>{0},
        std::vector<double>{9.0, 1.0, 8.0, 2.0, 7.0, 3.0}
    );
    const FakeRandomGenerator* fake_observer = fake.get();

    RandomFigureFactory factory(catalog, std::move(fake), 1.0, 10.0, 3);

    REQUIRE_THROWS_AS(factory.create(), std::runtime_error);
    REQUIRE(fake_observer->index_calls() == 1);
    REQUIRE(fake_observer->double_calls() == 6);
}

TEST_CASE("RandomFigureFactory supports single-value range where min equals max", "[RandomFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();
    RandomFigureFactory factory(catalog, 5.0, 5.0, 42u);

    for (int i = 0; i < 50; ++i) {
        auto figure = factory.create();
        const ParsedFigure parsed = parse_figure(*figure);

        REQUIRE_FALSE(parsed.dimensions.empty());
        for (const double value : parsed.dimensions) {
            REQUIRE(value == Catch::Approx(5.0));
        }
    }
}

// ==================== Layer 2: Reproducible statistical tests ====================

TEST_CASE("RandomFigureFactory generates valid builtin figures within configured range", "[RandomFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();
    constexpr double min_val = 10.0;
    constexpr double max_val = 25.0;

    RandomFigureFactory factory(catalog, min_val, max_val, 42u);

    for (int i = 0; i < 1000; ++i) {
        auto figure = factory.create();

        REQUIRE(figure != nullptr);
        REQUIRE(std::isfinite(figure->perimeter()));
        REQUIRE(figure->perimeter() > 0.0);

        const ParsedFigure parsed = parse_figure(*figure);
        const FigureCatalog::Descriptor* descriptor = catalog.find(parsed.type);

        REQUIRE(descriptor != nullptr);
        REQUIRE(parsed.dimensions.size() == descriptor->parameter_count);

        for (const double dimension : parsed.dimensions) {
            REQUIRE(std::isfinite(dimension));
            REQUIRE(dimension >= min_val);
            REQUIRE(dimension <= max_val);
        }
    }
}

TEST_CASE("RandomFigureFactory is reproducible with the same seed", "[RandomFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();
    RandomFigureFactory first_factory(catalog, 1.0, 50.0, 12345u);
    RandomFigureFactory second_factory(catalog, 1.0, 50.0, 12345u);

    for (int i = 0; i < 100; ++i) {
        auto first = first_factory.create();
        auto second = second_factory.create();

        REQUIRE(first->to_string() == second->to_string());
    }
}

TEST_CASE("RandomFigureFactory generates uniform distribution across figure types", "[RandomFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();
    RandomFigureFactory factory(catalog, 1.0, 100.0, 42u);

    std::map<std::string, std::size_t> counts;
    for (const auto& [name, descriptor] : catalog.entries()) {
        counts[name] = 0;
    }

    constexpr std::size_t sample_size = 9000;
    for (std::size_t i = 0; i < sample_size; ++i) {
        auto figure = factory.create();
        const ParsedFigure parsed = parse_figure(*figure);
        REQUIRE(counts.contains(parsed.type));
        ++counts[parsed.type];
    }

    // Chi-squared goodness-of-fit test for uniform distribution across k = 3 types.
    // Degrees of freedom = k - 1 = 2; critical value at alpha = 0.001 is 13.816.
    const double expected = static_cast<double>(sample_size) / static_cast<double>(counts.size());
    double chi_squared = 0.0;

    for (const auto& [name, observed] : counts) {
        const double diff = static_cast<double>(observed) - expected;
        chi_squared += (diff * diff) / expected;
    }

    REQUIRE(chi_squared < 13.816);
}

TEST_CASE("RandomFigureFactory generates uniformly distributed dimensions in range", "[RandomFigureFactory]") {
    // Use an unconstrained figure so geometric rejection (like triangle inequality)
    // does not bias the marginal distribution of individual dimensions.
    FigureCatalog catalog;
    catalog.register_figure<DummyOneParam, 1>("one");

    constexpr double min_val = 10.0;
    constexpr double max_val = 60.0;
    constexpr std::size_t bucket_count = 10;
    constexpr std::size_t sample_size = 10000;

    RandomFigureFactory factory(catalog, min_val, max_val, 42u);
    std::vector<std::size_t> buckets(bucket_count, 0);

    for (std::size_t i = 0; i < sample_size; ++i) {
        auto figure = factory.create();
        const ParsedFigure parsed = parse_figure(*figure);
        REQUIRE(parsed.dimensions.size() == 1);

        const double value = parsed.dimensions[0];
        REQUIRE(value >= min_val);
        REQUIRE(value <= max_val);

        const double normalized = (value - min_val) / (max_val - min_val);
        std::size_t bucket = static_cast<std::size_t>(normalized * static_cast<double>(bucket_count));
        if (bucket >= bucket_count) {
            bucket = bucket_count - 1;
        }
        ++buckets[bucket];
    }

    // Chi-squared test for 10 uniform buckets: df = 9, critical value at alpha = 0.001 is 27.877.
    const double expected = static_cast<double>(sample_size) / static_cast<double>(bucket_count);
    double chi_squared = 0.0;

    for (const std::size_t observed : buckets) {
        const double diff = static_cast<double>(observed) - expected;
        chi_squared += (diff * diff) / expected;
    }

    REQUIRE(chi_squared < 27.877);
}

TEST_CASE("RandomFigureFactory terminates when range always causes overflow", "[RandomFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();
    constexpr double huge = std::numeric_limits<double>::max() / 2.0;

    RandomFigureFactory factory(catalog, huge, huge, 42u, 10);

    REQUIRE_THROWS_AS(factory.create(), std::runtime_error);
}
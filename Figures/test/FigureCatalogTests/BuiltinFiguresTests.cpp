#include <memory>
#include <string>
#include <vector>
#include <numbers>
#include <stdexcept>

#include "Figure.hpp"
#include "FigureCatalog.hpp"
#include "BuiltinFigures.hpp"
#include "catch2/catch_all.hpp"

namespace {
class DummySquare : public Figure {
public:
    explicit DummySquare(double _side) : side(_side) {}

    double perimeter() const override {
        return 4.0 * side;
    }

    std::unique_ptr<Figure> clone() const override {
        return std::make_unique<DummySquare>(*this);
    }

    std::string to_string() const override {
        return "square " + std::to_string(static_cast<int>(side));
    }

private:
    double side;
};
}

TEST_CASE("register_builtin_figures registers all builtin figures", "[BuiltinFigures]") {
    SECTION("Registers into an empty catalog in sorted order") {
        FigureCatalog catalog;
        register_builtin_figures(catalog);

        REQUIRE(catalog.size() == 3);

        std::vector<std::string> names;
        for (const auto& [name, descriptor] : catalog.entries()) {
            names.push_back(name);
        }

        REQUIRE(names == std::vector<std::string>{"circle", "rectangle", "triangle"});
    }

    SECTION("Preserves already registered custom figures") {
        FigureCatalog catalog;
        catalog.register_figure<DummySquare, 1>("square");

        register_builtin_figures(catalog);

        REQUIRE(catalog.size() == 4);
        REQUIRE(catalog.find("square") != nullptr);
        REQUIRE(catalog.find("circle") != nullptr);
        REQUIRE(catalog.find("rectangle") != nullptr);
        REQUIRE(catalog.find("triangle") != nullptr);

        auto square = catalog.find("square")->creator({5.0});
        REQUIRE(square->to_string() == "square 5");
        REQUIRE(square->perimeter() == Catch::Approx(20.0));
    }

    SECTION("Throws when called twice on the same catalog") {
        FigureCatalog catalog;
        register_builtin_figures(catalog);

        REQUIRE_THROWS_AS(register_builtin_figures(catalog), std::invalid_argument);
    }

    SECTION("Throws when a builtin figure name is already registered") {
        FigureCatalog catalog;
        catalog.register_figure<DummySquare, 1>("circle");

        REQUIRE_THROWS_AS(register_builtin_figures(catalog), std::invalid_argument);
    }
}

TEST_CASE("create_builtin_figure_catalog returns a configured independent catalog", "[BuiltinFigures]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();

    REQUIRE(catalog.size() == 3);

    SECTION("Circle descriptor creates valid circles and enforces arity and validation") {
        const auto* descriptor = catalog.find("circle");
        REQUIRE(descriptor != nullptr);
        REQUIRE(descriptor->parameter_count == 1);

        auto circle = descriptor->creator({5.0});
        REQUIRE(circle != nullptr);
        REQUIRE(circle->to_string() == "circle 5");
        REQUIRE(circle->perimeter() == Catch::Approx(2.0 * std::numbers::pi * 5.0));

        REQUIRE_THROWS_AS(descriptor->creator({}), std::invalid_argument);
        REQUIRE_THROWS_AS(descriptor->creator({5.0, 6.0}), std::invalid_argument);
        REQUIRE_THROWS_AS(descriptor->creator({-5.0}), std::invalid_argument);
        REQUIRE_THROWS_AS(descriptor->creator({1e308}), std::overflow_error);
    }

    SECTION("Rectangle descriptor creates valid rectangles and enforces arity and validation") {
        const auto* descriptor = catalog.find("rectangle");
        REQUIRE(descriptor != nullptr);
        REQUIRE(descriptor->parameter_count == 2);

        auto rectangle = descriptor->creator({4.0, 6.0});
        REQUIRE(rectangle != nullptr);
        REQUIRE(rectangle->to_string() == "rectangle 4 6");
        REQUIRE(rectangle->perimeter() == Catch::Approx(20.0));

        REQUIRE_THROWS_AS(descriptor->creator({4.0}), std::invalid_argument);
        REQUIRE_THROWS_AS(descriptor->creator({4.0, 6.0, 8.0}), std::invalid_argument);
        REQUIRE_THROWS_AS(descriptor->creator({4.0, 0.0}), std::invalid_argument);
    }

    SECTION("Triangle descriptor creates valid triangles and enforces arity and validation") {
        const auto* descriptor = catalog.find("triangle");
        REQUIRE(descriptor != nullptr);
        REQUIRE(descriptor->parameter_count == 3);

        auto triangle = descriptor->creator({3.0, 4.0, 5.0});
        REQUIRE(triangle != nullptr);
        REQUIRE(triangle->to_string() == "triangle 3 4 5");
        REQUIRE(triangle->perimeter() == Catch::Approx(12.0));

        REQUIRE_THROWS_AS(descriptor->creator({3.0, 4.0}), std::invalid_argument);
        REQUIRE_THROWS_AS(descriptor->creator({3.0, 4.0, 5.0, 6.0}), std::invalid_argument);
        REQUIRE_THROWS_AS(descriptor->creator({1.0, 2.0, 10.0}), std::invalid_argument);
    }

    SECTION("Each call creates an independent catalog instance") {
        FigureCatalog first = create_builtin_figure_catalog();
        const FigureCatalog second = create_builtin_figure_catalog();

        first.register_figure<DummySquare, 1>("square");

        REQUIRE(first.size() == 4);
        REQUIRE(first.find("square") != nullptr);
        REQUIRE(second.size() == 3);
        REQUIRE(second.find("square") == nullptr);
    }
}
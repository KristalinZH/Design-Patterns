#include <memory>
#include <string>
#include <vector>
#include <numbers>
#include <stdexcept>
#include "Figure.hpp"
#include "FigureCatalog.hpp"
#include "BuiltinFigures.hpp"
#include "catch2/catch_all.hpp"
#include "StringFigureFactory.hpp"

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

TEST_CASE("StringFigureFactory creates figures from valid strings", "[StringFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();
    const StringFigureFactory factory(catalog);

    SECTION("Circle") {
        auto figure = factory.create_from_string("circle 5");

        REQUIRE(figure != nullptr);
        REQUIRE(figure->to_string() == "circle 5");
        REQUIRE(figure->perimeter() == Catch::Approx(2.0 * std::numbers::pi * 5.0));
    }

    SECTION("Rectangle") {
        auto figure = factory.create_from_string("rectangle 4 6");

        REQUIRE(figure != nullptr);
        REQUIRE(figure->to_string() == "rectangle 4 6");
        REQUIRE(figure->perimeter() == Catch::Approx(20.0));
    }

    SECTION("Triangle") {
        auto figure = factory.create_from_string("triangle 3 4 5");

        REQUIRE(figure != nullptr);
        REQUIRE(figure->to_string() == "triangle 3 4 5");
        REQUIRE(figure->perimeter() == Catch::Approx(12.0));
    }

    SECTION("Whitespace around parameters is accepted") {
        auto figure = factory.create_from_string("   circle   5   ");

        REQUIRE(figure != nullptr);
        REQUIRE(figure->to_string() == "circle 5");
    }
}

TEST_CASE("StringFigureFactory rejects invalid strings", "[StringFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();
    const StringFigureFactory factory(catalog);

    SECTION("Empty string") {
        REQUIRE_THROWS_AS(factory.create_from_string(""), std::invalid_argument);
    }

    SECTION("Whitespace-only string") {
        REQUIRE_THROWS_AS(factory.create_from_string("   \t  "), std::invalid_argument);
    }

    SECTION("Unknown figure type") {
        REQUIRE_THROWS_AS(factory.create_from_string("pentagon 5 5 5 5 5"), std::invalid_argument);
    }

    SECTION("Missing circle parameter") {
        REQUIRE_THROWS_AS(factory.create_from_string("circle"), std::invalid_argument);
    }

    SECTION("Missing rectangle parameter") {
        REQUIRE_THROWS_AS(factory.create_from_string("rectangle 5"), std::invalid_argument);
    }

    SECTION("Missing triangle parameter") {
        REQUIRE_THROWS_AS(factory.create_from_string("triangle 3 4"), std::invalid_argument);
    }

    SECTION("Non-numeric parameter") {
        REQUIRE_THROWS_AS(factory.create_from_string("circle abc"), std::invalid_argument);
    }

    SECTION("Partially numeric token") {
        REQUIRE_THROWS_AS(factory.create_from_string("circle 5abc"), std::invalid_argument);
    }

    SECTION("Parameter exceeding double range") {
        REQUIRE_THROWS_AS(factory.create_from_string("circle 1e1000"), std::invalid_argument);
    }

    SECTION("Too many circle parameters") {
        REQUIRE_THROWS_AS(factory.create_from_string("circle 5 10"), std::invalid_argument);
    }

    SECTION("Too many rectangle parameters") {
        REQUIRE_THROWS_AS(factory.create_from_string("rectangle 4 6 8"), std::invalid_argument);
    }

    SECTION("Too many triangle parameters") {
        REQUIRE_THROWS_AS(factory.create_from_string("triangle 3 4 5 6"), std::invalid_argument);
    }
}

TEST_CASE("StringFigureFactory delegates figure validation to constructors", "[StringFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();
    const StringFigureFactory factory(catalog);

    SECTION("Invalid circle radius") {
        REQUIRE_THROWS_AS(factory.create_from_string("circle -5"), std::invalid_argument);
    }

    SECTION("Invalid rectangle sides") {
        REQUIRE_THROWS_AS(factory.create_from_string("rectangle 4 0"), std::invalid_argument);
    }

    SECTION("Invalid triangle sides") {
        REQUIRE_THROWS_AS(factory.create_from_string("triangle 1 2 10"), std::invalid_argument);
    }

    SECTION("Circle perimeter overflow") {
        REQUIRE_THROWS_AS(factory.create_from_string("circle 1e308"), std::overflow_error);
    }
}

TEST_CASE("StringFigureFactory works with custom catalogs", "[StringFigureFactory]") {
    SECTION("Empty catalog rejects any figure") {
        const FigureCatalog empty_catalog;
        const StringFigureFactory factory(empty_catalog);

        REQUIRE_THROWS_AS(factory.create_from_string("circle 5"), std::invalid_argument);
    }

    SECTION("Supports newly registered custom figure without modifying factory") {
        FigureCatalog custom_catalog;
        custom_catalog.register_figure<DummySquare, 1>("square");

        const StringFigureFactory factory(custom_catalog);
        auto figure = factory.create_from_string("square 7");

        REQUIRE(figure != nullptr);
        REQUIRE(figure->to_string() == "square 7");
        REQUIRE(figure->perimeter() == Catch::Approx(28.0));
    }
}
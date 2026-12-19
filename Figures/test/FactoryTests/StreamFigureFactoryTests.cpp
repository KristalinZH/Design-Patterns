#include <string>
#include <numbers>
#include <sstream>
#include <stdexcept>
#include "FigureCatalog.hpp"
#include "BuiltinFigures.hpp"
#include "catch2/catch_all.hpp"
#include "StreamFigureFactory.hpp"

TEST_CASE("StreamFigureFactory creates figures from stream", "[StreamFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();

    SECTION("Creates a circle") {
        std::istringstream input("circle 5\n");
        StreamFigureFactory factory(catalog, input);

        auto figure = factory.create();

        REQUIRE(figure != nullptr);
        REQUIRE(figure->to_string() == "circle 5");
        REQUIRE(figure->perimeter() == Catch::Approx(2.0 * std::numbers::pi * 5.0));
    }

    SECTION("Creates a rectangle") {
        std::istringstream input("rectangle 4 6\n");
        StreamFigureFactory factory(catalog, input);

        auto figure = factory.create();

        REQUIRE(figure != nullptr);
        REQUIRE(figure->to_string() == "rectangle 4 6");
        REQUIRE(figure->perimeter() == Catch::Approx(20.0));
    }

    SECTION("Creates a triangle") {
        std::istringstream input("triangle 3 4 5\n");
        StreamFigureFactory factory(catalog, input);

        auto figure = factory.create();

        REQUIRE(figure != nullptr);
        REQUIRE(figure->to_string() == "triangle 3 4 5");
        REQUIRE(figure->perimeter() == Catch::Approx(12.0));
    }

    SECTION("Creates multiple figures sequentially") {
        std::istringstream input(
            "circle 5\n"
            "rectangle 4 6\n"
            "triangle 3 4 5\n"
        );
        StreamFigureFactory factory(catalog, input);

        auto first = factory.create();
        auto second = factory.create();
        auto third = factory.create();

        REQUIRE(first->to_string() == "circle 5");
        REQUIRE(second->to_string() == "rectangle 4 6");
        REQUIRE(third->to_string() == "triangle 3 4 5");
    }
}

TEST_CASE("StreamFigureFactory handles whitespace correctly", "[StreamFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();

    SECTION("Accepts leading and trailing whitespace") {
        std::istringstream input("   circle   5   \n");
        StreamFigureFactory factory(catalog, input);

        auto figure = factory.create();

        REQUIRE(figure->to_string() == "circle 5");
    }

    SECTION("Treats an empty line as an invalid representation") {
        std::istringstream input("\n");
        StreamFigureFactory factory(catalog, input);

        REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);
    }

    SECTION("Does not skip empty lines") {
        std::istringstream input(
            "circle 5\n"
            "\n"
            "rectangle 4 6\n"
        );
        StreamFigureFactory factory(catalog, input);

        REQUIRE(factory.create()->to_string() == "circle 5");
        REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);
        REQUIRE(factory.create()->to_string() == "rectangle 4 6");
    }
}

TEST_CASE("StreamFigureFactory handles end of stream", "[StreamFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();

    SECTION("Throws when stream is initially empty") {
        std::istringstream input("");
        StreamFigureFactory factory(catalog, input);

        REQUIRE_THROWS_AS(factory.create(), std::out_of_range);
    }

    SECTION("Throws after all figures have been read") {
        std::istringstream input("circle 5\n");
        StreamFigureFactory factory(catalog, input);

        REQUIRE(factory.create()->to_string() == "circle 5");
        REQUIRE_THROWS_AS(factory.create(), std::out_of_range);
    }

    SECTION("Reads the last line without a trailing newline") {
        std::istringstream input("circle 5");
        StreamFigureFactory factory(catalog, input);

        REQUIRE(factory.create()->to_string() == "circle 5");
        REQUIRE_THROWS_AS(factory.create(), std::out_of_range);
    }
}

TEST_CASE("StreamFigureFactory handles invalid figure representations", "[StreamFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();

    SECTION("Propagates an exception for an unknown figure type") {
        std::istringstream input("pentagon 5 5 5 5 5\n");
        StreamFigureFactory factory(catalog, input);

        REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);
    }

    SECTION("Propagates an exception for missing parameters") {
        std::istringstream input("rectangle 5\n");
        StreamFigureFactory factory(catalog, input);

        REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);
    }

    SECTION("Propagates an exception for non-numeric parameters") {
        std::istringstream input("circle abc\n");
        StreamFigureFactory factory(catalog, input);

        REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);
    }

    SECTION("Propagates constructor validation exceptions") {
        std::istringstream input("triangle 1 2 10\n");
        StreamFigureFactory factory(catalog, input);

        REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);
    }
}

TEST_CASE("StreamFigureFactory can continue reading after invalid input", "[StreamFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();
    std::istringstream input(
        "circle 5\n"
        "invalid data\n"
        "rectangle 4 6\n"
    );
    StreamFigureFactory factory(catalog, input);

    REQUIRE(factory.create()->to_string() == "circle 5");
    REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);
    REQUIRE(factory.create()->to_string() == "rectangle 4 6");
}

TEST_CASE("StreamFigureFactory does not consume subsequent lines when parsing fails", "[StreamFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();
    std::istringstream input(
        "circle abc\n"
        "triangle 3 4 5\n"
    );
    StreamFigureFactory factory(catalog, input);

    REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);
    REQUIRE(factory.create()->to_string() == "triangle 3 4 5");
}

TEST_CASE("StreamFigureFactory distinguishes end of stream from read errors", "[StreamFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();

    SECTION("Throws runtime_error when stream has badbit") {
        std::istringstream input("circle 5\n");
        input.setstate(std::ios::badbit);

        StreamFigureFactory factory(catalog, input);

        REQUIRE_THROWS_AS(factory.create(), std::runtime_error);
    }
}
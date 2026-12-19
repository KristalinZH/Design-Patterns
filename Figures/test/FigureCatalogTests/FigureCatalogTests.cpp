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
class DummyFigure : public Figure {
public:
    DummyFigure(double _a, double _b) : a(_a), b(_b) {}

    double perimeter() const override {
        return a + b;
    }

    std::unique_ptr<Figure> clone() const override {
        return std::make_unique<DummyFigure>(*this);
    }

    std::string to_string() const override {
        return "dummy " + std::to_string(static_cast<int>(a)) + " " +
               std::to_string(static_cast<int>(b));
    }

private:
    double a;
    double b;
};
}

TEST_CASE("FigureCatalog starts empty", "[FigureCatalog]") {
    const FigureCatalog catalog;

    REQUIRE(catalog.empty());
    REQUIRE(catalog.size() == 0);
    REQUIRE(catalog.entries().empty());
    REQUIRE(catalog.find("circle") == nullptr);
}

TEST_CASE("FigureCatalog registers and retrieves figures", "[FigureCatalog]") {
    FigureCatalog catalog;

    SECTION("Manual registration with creator lambda") {
        catalog.register_figure(
            "dummy",
            2,
            [](const std::vector<double>& params) {
                return std::make_unique<DummyFigure>(params[0], params[1]);
            }
        );

        REQUIRE_FALSE(catalog.empty());
        REQUIRE(catalog.size() == 1);

        const FigureCatalog::Descriptor* descriptor = catalog.find("dummy");
        REQUIRE(descriptor != nullptr);
        REQUIRE(descriptor->parameter_count == 2);

        auto figure = descriptor->creator({3.0, 4.0});
        REQUIRE(figure != nullptr);
        REQUIRE(figure->to_string() == "dummy 3 4");
        REQUIRE(figure->perimeter() == Catch::Approx(7.0));
    }

    SECTION("Templated registration unpacks constructor parameters") {
        catalog.register_figure<DummyFigure, 2>("dummy");

        const FigureCatalog::Descriptor* descriptor = catalog.find("dummy");
        REQUIRE(descriptor != nullptr);
        REQUIRE(descriptor->parameter_count == 2);

        auto figure = descriptor->creator({5.0, 6.0});
        REQUIRE(figure != nullptr);
        REQUIRE(figure->to_string() == "dummy 5 6");
        REQUIRE(figure->perimeter() == Catch::Approx(11.0));

        REQUIRE_THROWS_AS(descriptor->creator({5.0}), std::invalid_argument);
        REQUIRE_THROWS_AS(descriptor->creator({5.0, 6.0, 7.0}), std::invalid_argument);
    }

    SECTION("Entries are stored in deterministic alphabetical order") {
        catalog.register_figure<DummyFigure, 2>("zebra");
        catalog.register_figure<DummyFigure, 2>("alpha");
        catalog.register_figure<DummyFigure, 2>("middle");

        std::vector<std::string> names;
        for (const auto& [name, descriptor] : catalog.entries()) {
            names.push_back(name);
        }

        REQUIRE(names == std::vector<std::string>{"alpha", "middle", "zebra"});
    }
}

TEST_CASE("FigureCatalog rejects invalid registrations", "[FigureCatalog]") {
    FigureCatalog catalog;

    SECTION("Empty figure name") {
        REQUIRE_THROWS_AS(
            (catalog.register_figure<DummyFigure, 2>("")),
            std::invalid_argument
        );
    }

    SECTION("Empty creator function") {
        REQUIRE_THROWS_AS(
            (catalog.register_figure("dummy", 2, nullptr)),
            std::invalid_argument
        );
    }

    SECTION("Duplicate figure name") {
        catalog.register_figure<DummyFigure, 2>("dummy");

        REQUIRE_THROWS_AS(
            (catalog.register_figure<DummyFigure, 2>("dummy")),
            std::invalid_argument
        );
    }
}

TEST_CASE("Builtin figures are registered correctly", "[FigureCatalog][BuiltinFigures]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();

    REQUIRE(catalog.size() == 3);

    SECTION("Circle descriptor") {
        const auto* descriptor = catalog.find("circle");
        REQUIRE(descriptor != nullptr);
        REQUIRE(descriptor->parameter_count == 1);

        auto figure = descriptor->creator({5.0});
        REQUIRE(figure->to_string() == "circle 5");
        REQUIRE(figure->perimeter() == Catch::Approx(2.0 * std::numbers::pi * 5.0));
    }

    SECTION("Rectangle descriptor") {
        const auto* descriptor = catalog.find("rectangle");
        REQUIRE(descriptor != nullptr);
        REQUIRE(descriptor->parameter_count == 2);

        auto figure = descriptor->creator({4.0, 6.0});
        REQUIRE(figure->to_string() == "rectangle 4 6");
        REQUIRE(figure->perimeter() == Catch::Approx(20.0));
    }

    SECTION("Triangle descriptor") {
        const auto* descriptor = catalog.find("triangle");
        REQUIRE(descriptor != nullptr);
        REQUIRE(descriptor->parameter_count == 3);

        auto figure = descriptor->creator({3.0, 4.0, 5.0});
        REQUIRE(figure->to_string() == "triangle 3 4 5");
        REQUIRE(figure->perimeter() == Catch::Approx(12.0));
    }

    SECTION("Registering builtin figures twice into the same catalog fails") {
        FigureCatalog duplicate_catalog;
        register_builtin_figures(duplicate_catalog);

        REQUIRE_THROWS_AS(
            register_builtin_figures(duplicate_catalog),
            std::invalid_argument
        );
    }
}
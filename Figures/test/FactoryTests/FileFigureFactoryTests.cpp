#include <atomic>
#include <string>
#include <memory>
#include <chrono>
#include <fstream>
#include <numbers>
#include <stdexcept>
#include <filesystem>
#include "BuiltinFigures.hpp"
#include "Figure.hpp"
#include "FigureCatalog.hpp"
#include "catch2/catch_all.hpp"
#include "FileFigureFactory.hpp"

namespace {
class TempFile {
public:
    explicit TempFile(const std::string& content, const std::string& name_prefix = "figures_test_") {
        static std::atomic<std::size_t> counter{0};
        const auto timestamp = std::chrono::steady_clock::now().time_since_epoch().count();
        const std::string filename =
            name_prefix + std::to_string(timestamp) + "_" + std::to_string(counter++) + ".txt";

        file_path = std::filesystem::temp_directory_path() / filename;

        std::ofstream output(file_path);
        if (!output.is_open()) {
            throw std::runtime_error("Failed to create temporary test file");
        }

        output << content;
        output.close();
    }

    TempFile(const TempFile&) = delete;
    TempFile& operator=(const TempFile&) = delete;

    ~TempFile() {
        std::error_code ec;
        std::filesystem::remove(file_path, ec);
    }

    std::string path_string() const {
        return file_path.string();
    }

private:
    std::filesystem::path file_path;
};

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

TEST_CASE("FileFigureFactory validates file path on construction", "[FileFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();

    SECTION("Rejects empty filename") {
        REQUIRE_THROWS_AS(
            FileFigureFactory(catalog, ""),
            std::invalid_argument
        );
    }

    SECTION("Rejects non-existent file") {
        const auto missing_path =
            std::filesystem::temp_directory_path() / "non_existent_figures_file_987654321.txt";

        REQUIRE_THROWS_AS(
            FileFigureFactory(catalog, missing_path.string()),
            std::runtime_error
        );
    }
}

TEST_CASE("FileFigureFactory reads figures from file", "[FileFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();

    SECTION("Reads multiple figures sequentially and detects EOF") {
        const TempFile temp_file(
            "circle 5\n"
            "rectangle 4 6\n"
            "triangle 3 4 5\n"
        );
        FileFigureFactory factory(catalog, temp_file.path_string());

        auto first = factory.create();
        auto second = factory.create();
        auto third = factory.create();

        REQUIRE(first->to_string() == "circle 5");
        REQUIRE(first->perimeter() == Catch::Approx(2.0 * std::numbers::pi * 5.0));

        REQUIRE(second->to_string() == "rectangle 4 6");
        REQUIRE(second->perimeter() == Catch::Approx(20.0));

        REQUIRE(third->to_string() == "triangle 3 4 5");
        REQUIRE(third->perimeter() == Catch::Approx(12.0));

        REQUIRE_THROWS_AS(factory.create(), std::out_of_range);
    }

    SECTION("Handles empty file") {
        const TempFile temp_file("");
        FileFigureFactory factory(catalog, temp_file.path_string());

        REQUIRE_THROWS_AS(factory.create(), std::out_of_range);
    }

    SECTION("Supports filenames with spaces") {
        const TempFile temp_file("circle 10\n", "figures with spaces ");
        FileFigureFactory factory(catalog, temp_file.path_string());

        auto figure = factory.create();
        REQUIRE(figure->to_string() == "circle 10");
    }
}

TEST_CASE("FileFigureFactory handles invalid lines and continues reading", "[FileFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();

    const TempFile temp_file(
        "circle 5\n"
        "triangle 1 2 10\n"
        "unknown 1 2\n"
        "rectangle 2 3\n"
    );
    FileFigureFactory factory(catalog, temp_file.path_string());

    REQUIRE(factory.create()->to_string() == "circle 5");
    REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);
    REQUIRE_THROWS_AS(factory.create(), std::invalid_argument);
    REQUIRE(factory.create()->to_string() == "rectangle 2 3");
    REQUIRE_THROWS_AS(factory.create(), std::out_of_range);
}

TEST_CASE("FileFigureFactory works with custom catalog", "[FileFigureFactory]") {
    FigureCatalog custom_catalog;
    custom_catalog.register_figure<DummySquare, 1>("square");

    const TempFile temp_file("square 9\n");
    FileFigureFactory factory(custom_catalog, temp_file.path_string());

    auto figure = factory.create();
    REQUIRE(figure->to_string() == "square 9");
    REQUIRE(figure->perimeter() == Catch::Approx(36.0));
}
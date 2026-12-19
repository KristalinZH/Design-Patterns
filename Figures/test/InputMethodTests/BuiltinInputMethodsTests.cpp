#include <atomic>
#include <chrono>
#include <memory>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <filesystem>

#include "Figure.hpp"
#include "FigureCatalog.hpp"
#include "FigureFactory.hpp"
#include "BuiltinFigures.hpp"
#include "AbstractFigureFactory.hpp"
#include "BuiltinInputMethods.hpp"
#include "catch2/catch_all.hpp"

namespace {
class TempFile {
public:
    explicit TempFile(const std::string& content, const std::string& prefix = "builtin_input_test_") {
        static std::atomic<std::size_t> counter{0};
        const auto timestamp = std::chrono::steady_clock::now().time_since_epoch().count();
        const std::string filename =
            prefix + std::to_string(timestamp) + "_" + std::to_string(counter++) + ".txt";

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

class StubFigure : public Figure {
public:
    explicit StubFigure(std::string _text) : text(std::move(_text)) {}

    double perimeter() const override { return 1.0; }

    std::unique_ptr<Figure> clone() const override {
        return std::make_unique<StubFigure>(*this);
    }

    std::string to_string() const override { return text; }

private:
    std::string text;
};

class StubFactory : public FigureFactory {
public:
    explicit StubFactory(std::string _text) : text(std::move(_text)) {}

    std::unique_ptr<Figure> create() override {
        return std::make_unique<StubFigure>(text);
    }

private:
    std::string text;
};
}  // namespace

TEST_CASE("register_builtin_input_methods registers all builtin methods", "[BuiltinInputMethods]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();

    SECTION("Registers into an empty factory in sorted order") {
        AbstractFigureFactory factory;
        register_builtin_input_methods(factory, catalog);

        REQUIRE(factory.size() == 3);
        REQUIRE(
            factory.available_methods() ==
            std::vector<std::string>{"file <filename>", "random [min max]", "stdin"}
        );
    }

    SECTION("Preserves already registered custom methods") {
        AbstractFigureFactory factory;
        factory.register_method(
            "preset",
            "preset <name>",
            [](const std::string& args) {
                return std::make_unique<StubFactory>(args);
            }
        );

        std::istringstream fake_stdin("circle 4\n");
        register_builtin_input_methods(factory, catalog, fake_stdin);

        REQUIRE(factory.size() == 4);
        REQUIRE(
            factory.available_methods() ==
            std::vector<std::string>{
                "file <filename>",
                "preset <name>",
                "random [min max]",
                "stdin"
            }
        );

        auto custom = factory.create_factory("preset demo");
        REQUIRE(custom->create()->to_string() == "demo");

        auto builtin = factory.create_factory("stdin");
        REQUIRE(builtin->create()->to_string() == "circle 4");
    }

    SECTION("Throws when called twice on the same factory") {
        AbstractFigureFactory factory;
        register_builtin_input_methods(factory, catalog);

        REQUIRE_THROWS_AS(
            register_builtin_input_methods(factory, catalog),
            std::invalid_argument
        );
    }

    SECTION("Throws when a builtin method name is already registered (case-insensitive)") {
        AbstractFigureFactory factory;
        factory.register_method(
            "STDIN",
            "stdin custom",
            [](const std::string&) {
                return std::make_unique<StubFactory>("custom");
            }
        );

        REQUIRE_THROWS_AS(
            register_builtin_input_methods(factory, catalog),
            std::invalid_argument
        );
    }
}

TEST_CASE("create_builtin_abstract_factory builds a configured factory", "[BuiltinInputMethods]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();

    SECTION("Contains all builtin methods with default std::cin stream") {
        const AbstractFigureFactory abstract_factory = create_builtin_abstract_factory(catalog);

        REQUIRE(abstract_factory.size() == 3);
        REQUIRE(
            abstract_factory.available_methods() ==
            std::vector<std::string>{"file <filename>", "random [min max]", "stdin"}
        );

        // Constructing the STDIN factory does not read from std::cin until create() is called.
        auto stdin_factory = abstract_factory.create_factory("stdin");
        REQUIRE(stdin_factory != nullptr);
    }

    SECTION("Rejects unknown or empty commands") {
        const AbstractFigureFactory abstract_factory = create_builtin_abstract_factory(catalog);

        REQUIRE_THROWS_AS(abstract_factory.create_factory(""), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.create_factory("   \t  "), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.create_factory("network 127.0.0.1"), std::invalid_argument);
    }
}

TEST_CASE("Builtin STDIN method creates StreamFigureFactory bound to injected stream", "[BuiltinInputMethods]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();
    std::istringstream fake_stdin("circle 5\nrectangle 2 3\n");

    const AbstractFigureFactory abstract_factory =
        create_builtin_abstract_factory(catalog, fake_stdin);

    SECTION("Reads figures from injected stream") {
        auto factory = abstract_factory.create_factory("STDIN");

        REQUIRE(factory != nullptr);
        REQUIRE(factory->create()->to_string() == "circle 5");
        REQUIRE(factory->create()->to_string() == "rectangle 2 3");
    }

    SECTION("Rejects unexpected arguments") {
        REQUIRE_THROWS_AS(abstract_factory.create_factory("stdin extra"), std::invalid_argument);
    }
}

TEST_CASE("Builtin File method creates FileFigureFactory", "[BuiltinInputMethods]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();
    const AbstractFigureFactory abstract_factory = create_builtin_abstract_factory(catalog);

    SECTION("Reads figures from file including filenames with spaces") {
        const TempFile temp_file("triangle 3 4 5\ncircle 2\n", "my shapes ");
        auto factory = abstract_factory.create_factory("file " + temp_file.path_string());

        REQUIRE(factory != nullptr);
        REQUIRE(factory->create()->to_string() == "triangle 3 4 5");
        REQUIRE(factory->create()->to_string() == "circle 2");
    }

    SECTION("Rejects missing filename") {
        REQUIRE_THROWS_AS(abstract_factory.create_factory("file"), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.create_factory("file    "), std::invalid_argument);
    }

    SECTION("Rejects non-existent file") {
        const auto missing =
            std::filesystem::temp_directory_path() / "does_not_exist_builtin_input_12345.txt";

        REQUIRE_THROWS_AS(
            abstract_factory.create_factory("file " + missing.string()),
            std::runtime_error
        );
    }
}

TEST_CASE("Builtin Random method creates RandomFigureFactory", "[BuiltinInputMethods]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();
    const AbstractFigureFactory abstract_factory = create_builtin_abstract_factory(catalog);

    SECTION("Accepts default range without arguments") {
        auto factory = abstract_factory.create_factory("random");

        REQUIRE(factory != nullptr);
        auto figure = factory->create();
        REQUIRE(figure != nullptr);
        REQUIRE(figure->perimeter() > 0.0);
    }

    SECTION("Accepts custom min and max bounds") {
        auto factory = abstract_factory.create_factory("RANDOM 10 10");

        REQUIRE(factory != nullptr);
        auto figure = factory->create();

        std::istringstream parsed(figure->to_string());
        std::string type;
        REQUIRE(static_cast<bool>(parsed >> type));

        double dim = 0.0;
        while (parsed >> dim) {
            REQUIRE(dim == Catch::Approx(10.0));
        }
        REQUIRE(parsed.eof());
    }

    SECTION("Rejects malformed or invalid random bounds") {
        REQUIRE_THROWS_AS(abstract_factory.create_factory("random 10"), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.create_factory("random 1 2 3"), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.create_factory("random 1 abc"), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.create_factory("random 1 5abc"), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.create_factory("random 1 1e1000"), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.create_factory("random 20 10"), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.create_factory("random -5 10"), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.create_factory("random 0 10"), std::invalid_argument);
    }
}
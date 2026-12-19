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
#include "FigureFactory.hpp"
#include "FigureCatalog.hpp"
#include "BuiltinFigures.hpp"
#include "catch2/catch_all.hpp"
#include "BuiltinInputMethods.hpp"
#include "AbstractFigureFactory.hpp"

namespace {
class TempFile {
public:
    explicit TempFile(const std::string& content, const std::string& prefix = "abstract_factory_test_") {
        static std::atomic<std::size_t> counter{0};
        const auto timestamp = std::chrono::steady_clock::now().time_since_epoch().count();
        const std::string filename = prefix + std::to_string(timestamp) + "_" + std::to_string(counter++) + ".txt";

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

class DummyFigure : public Figure {
public:
    explicit DummyFigure(std::string _label) : label(std::move(_label)) {}

    double perimeter() const override { return 1.0; }

    std::unique_ptr<Figure> clone() const override {
        return std::make_unique<DummyFigure>(*this);
    }

    std::string to_string() const override { return label; }

private:
    std::string label;
};

class ConstantFigureFactory : public FigureFactory {
public:
    explicit ConstantFigureFactory(std::string _label) : label(std::move(_label)) {}

    std::unique_ptr<Figure> create() override {
        return std::make_unique<DummyFigure>(label);
    }

private:
    std::string label;
};
}  // namespace

TEST_CASE("AbstractFigureFactory registers and resolves custom methods", "[AbstractFigureFactory]") {
    AbstractFigureFactory abstract_factory;

    REQUIRE(abstract_factory.empty());
    REQUIRE(abstract_factory.size() == 0);

    abstract_factory.register_method(
        "Preset",
        "preset <label>",
        [](const std::string& args) {
            return std::make_unique<ConstantFigureFactory>(args);
        }
    );

    REQUIRE_FALSE(abstract_factory.empty());
    REQUIRE(abstract_factory.size() == 1);
    REQUIRE(abstract_factory.available_methods() == std::vector<std::string>{"preset <label>"});

    SECTION("Method lookup is case-insensitive and forwards trimmed arguments") {
        auto factory = abstract_factory.create_factory("  pReSeT   hello world   ");
        REQUIRE(factory != nullptr);
        REQUIRE(factory->create()->to_string() == "hello world");
    }
}

TEST_CASE("AbstractFigureFactory rejects invalid registrations", "[AbstractFigureFactory]") {
    AbstractFigureFactory abstract_factory;

    const auto dummy_creator = [](const std::string&) {
        return std::make_unique<ConstantFigureFactory>("x");
    };

    SECTION("Empty or whitespace name") {
        REQUIRE_THROWS_AS(abstract_factory.register_method("", "u", dummy_creator), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.register_method("two words", "u", dummy_creator), std::invalid_argument);
    }

    SECTION("Empty usage description") {
        REQUIRE_THROWS_AS(abstract_factory.register_method("custom", "", dummy_creator), std::invalid_argument);
    }

    SECTION("Null creator") {
        REQUIRE_THROWS_AS(abstract_factory.register_method("custom", "custom", nullptr), std::invalid_argument);
    }

    SECTION("Duplicate method name (case-insensitive)") {
        abstract_factory.register_method("custom", "custom", dummy_creator);

        REQUIRE_THROWS_AS(
            abstract_factory.register_method("CUSTOM", "custom", dummy_creator),
            std::invalid_argument
        );
    }
}

TEST_CASE("AbstractFigureFactory rejects empty or unknown commands", "[AbstractFigureFactory]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();
    const AbstractFigureFactory abstract_factory = create_builtin_abstract_factory(catalog);

    REQUIRE_THROWS_AS(abstract_factory.create_factory(""), std::invalid_argument);
    REQUIRE_THROWS_AS(abstract_factory.create_factory("   \t  "), std::invalid_argument);
    REQUIRE_THROWS_AS(abstract_factory.create_factory("network 127.0.0.1"), std::invalid_argument);
}

TEST_CASE("Builtin input methods are registered and listed in sorted order", "[AbstractFigureFactory][BuiltinInputMethods]") {
    const FigureCatalog catalog = create_builtin_figure_catalog();
    const AbstractFigureFactory abstract_factory = create_builtin_abstract_factory(catalog);

    REQUIRE(abstract_factory.size() == 3);
    REQUIRE(
        abstract_factory.available_methods() ==
        std::vector<std::string>{"file <filename>", "random [min max]", "stdin"}
    );
}

TEST_CASE("Builtin STDIN input method creates StreamFigureFactory bound to stream", "[AbstractFigureFactory][BuiltinInputMethods]") {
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

TEST_CASE("Builtin File input method creates FileFigureFactory", "[AbstractFigureFactory][BuiltinInputMethods]") {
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
            std::filesystem::temp_directory_path() / "does_not_exist_abstract_factory_12345.txt";

        REQUIRE_THROWS_AS(
            abstract_factory.create_factory("file " + missing.string()),
            std::runtime_error
        );
    }
}

TEST_CASE("Builtin Random input method creates RandomFigureFactory", "[AbstractFigureFactory][BuiltinInputMethods]") {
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
        parsed >> type;

        double dim = 0.0;
        while (parsed >> dim) {
            REQUIRE(dim == Catch::Approx(10.0));
        }
    }

    SECTION("Rejects malformed or invalid random bounds") {
        REQUIRE_THROWS_AS(abstract_factory.create_factory("random 10"), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.create_factory("random 1 2 3"), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.create_factory("random 1 abc"), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.create_factory("random 1 5abc"), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.create_factory("random 20 10"), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.create_factory("random -5 10"), std::invalid_argument);
        REQUIRE_THROWS_AS(abstract_factory.create_factory("random 0 10"), std::invalid_argument);
    }
}
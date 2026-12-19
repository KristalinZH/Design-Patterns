#include <string>
#include <vector>
#include <sstream>
#include <stdexcept>

#include "FileFigureFactory.hpp"
#include "BuiltinInputMethods.hpp"
#include "RandomFigureFactory.hpp"
#include "StreamFigureFactory.hpp"

namespace {
double parse_double_token(const std::string& token) {
    std::istringstream stream(token);
    double value = 0.0;

    if (!(stream >> value) || !stream.eof()) {
        throw std::invalid_argument("Invalid numeric argument: " + token);
    }

    return value;
}
}

void register_builtin_input_methods(AbstractFigureFactory& factory, const FigureCatalog& catalog, std::istream& stdin_stream) {
    factory.register_method(
        "stdin",
        "stdin",
        [&catalog, &stdin_stream](const std::string& args) -> std::unique_ptr<FigureFactory> {
            if (!args.empty()) {
                throw std::invalid_argument("STDIN method does not accept arguments");
            }
            return std::make_unique<StreamFigureFactory>(catalog, stdin_stream);
        }
    );

    factory.register_method(
        "file",
        "file <filename>",
        [&catalog](const std::string& args) -> std::unique_ptr<FigureFactory> {
            if (args.empty()) {
                throw std::invalid_argument("Expected format: file <filename>");
            }
            return std::make_unique<FileFigureFactory>(catalog, args);
        }
    );

    factory.register_method(
        "random",
        "random [min max]",
        [&catalog](const std::string& args) -> std::unique_ptr<FigureFactory> {
            if (args.empty()) {
                return std::make_unique<RandomFigureFactory>(catalog);
            }

            std::istringstream input(args);
            std::vector<double> bounds;
            std::string token;

            while (input >> token) {
                bounds.push_back(parse_double_token(token));
            }

            if (bounds.size() != 2) {
                throw std::invalid_argument("Expected format: random [min max]");
            }

            return std::make_unique<RandomFigureFactory>(catalog, bounds[0], bounds[1]);
        }
    );
}

AbstractFigureFactory create_builtin_abstract_factory( const FigureCatalog& catalog, std::istream& stdin_stream) {
    AbstractFigureFactory factory;
    register_builtin_input_methods(factory, catalog, stdin_stream);
    return factory;
}
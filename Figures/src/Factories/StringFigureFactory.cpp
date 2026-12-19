#include <vector>
#include <sstream>
#include <stdexcept>
#include "StringFigureFactory.hpp"

StringFigureFactory::StringFigureFactory(const FigureCatalog& _catalog) : catalog(_catalog) {}

std::unique_ptr<Figure> StringFigureFactory::create_from_string(const std::string& representation) const {
    std::istringstream input(representation);

    std::string figure_type;
    if (!(input >> figure_type)) {
        throw std::invalid_argument("Empty figure representation");
    }

    std::vector<double> parameters;
    std::string token;

    while (input >> token) {
        std::istringstream token_stream(token);
        double value = 0.0;

        if (!(token_stream >> value) || !token_stream.eof()) {
            throw std::invalid_argument("Invalid figure parameter: " + token);
        }

        parameters.push_back(value);
    }

    const FigureCatalog::Descriptor* descriptor = catalog.find(figure_type);
    if (descriptor == nullptr) {
        throw std::invalid_argument("Unknown figure type: " + figure_type);
    }

    if (parameters.size() != descriptor->parameter_count) {
        throw std::invalid_argument("Invalid number of parameters for figure: " + figure_type);
    }

    return descriptor->creator(parameters);
}
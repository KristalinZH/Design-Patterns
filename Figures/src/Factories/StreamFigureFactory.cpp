#include <string>
#include <stdexcept>

#include "StreamFigureFactory.hpp"

StreamFigureFactory::StreamFigureFactory(const FigureCatalog& _catalog, std::istream& _input) : input(_input), stringFactory(_catalog) {}

std::unique_ptr<Figure> StreamFigureFactory::create() {
    std::string representation;

    if (!std::getline(input, representation)) {
        if (input.bad()) {
            throw std::runtime_error("Failed to read from input stream");
        }

        if (input.eof()) {
            throw std::out_of_range("No more figures available in stream");
        }

        throw std::runtime_error("Failed to read from input stream");
    }

    return stringFactory.create_from_string(representation);
}

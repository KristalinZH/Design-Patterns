#include <stdexcept>
#include "FileFigureFactory.hpp"

std::ifstream FileFigureFactory::openFile(const std::string& filename) {
    if (filename.empty()) {
        throw std::invalid_argument("Filename cannot be empty");
    }

    std::ifstream stream(filename);
    if (!stream.is_open()) {
        throw std::runtime_error("Couldn't open file: " + filename);
    }

    return stream;
}

FileFigureFactory::FileFigureFactory(const FigureCatalog& _catalog, const std::string& filename) : fileStream(openFile(filename)), streamFactory(_catalog, fileStream) {}


std::unique_ptr<Figure> FileFigureFactory::create() {
    return streamFactory.create();
}
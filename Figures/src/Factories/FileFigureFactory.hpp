#ifndef FILE_FIGURE_FACTORY_HPP
#define FILE_FIGURE_FACTORY_HPP

#include <fstream>
#include <string>
#include <memory>
#include "StreamFigureFactory.hpp"

class FileFigureFactory : public FigureFactory {
public:
    FileFigureFactory(const FigureCatalog& _catalog, const std::string& filename);

    FileFigureFactory(const FileFigureFactory&) = delete;
    FileFigureFactory& operator=(const FileFigureFactory&) = delete;

    FileFigureFactory(FileFigureFactory&&) = delete;
    FileFigureFactory& operator=(FileFigureFactory&&) = delete;

    ~FileFigureFactory() override = default;

    std::unique_ptr<Figure> create() override;
private:
    static std::ifstream openFile(const std::string& filename);

    std::ifstream fileStream;
    StreamFigureFactory streamFactory;
};

#endif
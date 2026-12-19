#ifndef STRING_FIGURE_FACTORY
#define STRING_FIGURE_FACTORY

#include <memory>
#include <string>
#include "Figure.hpp"
#include "FigureCatalog.hpp"

class StringFigureFactory {
    public:
        explicit StringFigureFactory(const FigureCatalog& _catalog);
        std::unique_ptr<Figure> create_from_string(const std::string& representation) const;
    private:
        const FigureCatalog& catalog;
};

#endif
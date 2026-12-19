#include "Circle.hpp"
#include "Triangle.hpp"
#include "Rectangle.hpp"
#include "BuiltinFigures.hpp"

void register_builtin_figures(FigureCatalog& catalog) {
    catalog.register_figure<Circle, 1>("circle");
    catalog.register_figure<Rectangle, 2>("rectangle");
    catalog.register_figure<Triangle, 3>("triangle");
}

FigureCatalog create_builtin_figure_catalog() {
    FigureCatalog catalog;
    register_builtin_figures(catalog);
    return catalog;
}
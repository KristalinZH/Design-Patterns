#ifndef BUILTIN_INPUT_METHODS_HPP
#define BUILTIN_INPUT_METHODS_HPP

#include <iostream>

#include "AbstractFigureFactory.hpp"
#include "FigureCatalog.hpp"

void register_builtin_input_methods(AbstractFigureFactory& factory, const FigureCatalog& catalog, std::istream& stdin_stream = std::cin);

AbstractFigureFactory create_builtin_abstract_factory(const FigureCatalog& catalog, std::istream& stdin_stream = std::cin);

#endif
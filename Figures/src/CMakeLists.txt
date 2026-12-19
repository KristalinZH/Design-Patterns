add_library(figureslib STATIC)

set_target_properties(figureslib PROPERTIES OUTPUT_NAME "figureslib")

target_sources(
    figureslib
    PRIVATE
        "Figures/Figure.hpp"
        "Figures/Circle.hpp"
        "Figures/Triangle.hpp"
        "Figures/Rectangle.hpp"
        "Figures/Utility/ParamValidation.hpp"
        "Figures/StringConvertible.hpp"
        "Factories/StringFigureFactory.hpp"
        "Factories/StreamFigureFactory.hpp"
        "Factories/FileFigureFactory.hpp"
        "Factories/RandomGenerators/RandomGenerator.hpp"
        "Factories/RandomGenerators/Mt19937RandomGenerator.hpp"
        "Factories/RandomFigureFactory.hpp"
        "Factories/AbstractFigureFactory.hpp"
        "FigureCatalog/FigureCatalog.hpp"
        "FigureCatalog/BuiltinFigures.hpp"
        "InputMethods/BuiltinInputMethods.hpp"

        "Figures/Circle.cpp"
        "Figures/Triangle.cpp"
        "Figures/Rectangle.cpp"
        "Figures/Utility/ParamValidation.cpp"
        "Factories/StringFigureFactory.cpp"
        "Factories/StreamFigureFactory.cpp"
        "Factories/FileFigureFactory.cpp"
        "Factories/RandomGenerators/Mt19937RandomGenerator.cpp"
        "Factories/RandomFigureFactory.cpp"
        "Factories/AbstractFigureFactory.cpp"
        "FigureCatalog/FigureCatalog.cpp"
        "FigureCatalog/BuiltinFigures.cpp"
        "InputMethods/BuiltinInputMethods.cpp"

)

target_include_directories(
    figureslib
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/Factories/RandomGenerators"
        "${CMAKE_CURRENT_SOURCE_DIR}/FigureCatalog"
        "${CMAKE_CURRENT_SOURCE_DIR}/InputMethods"
        "${CMAKE_CURRENT_SOURCE_DIR}/Factories"
        "${CMAKE_CURRENT_SOURCE_DIR}/Figures"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/Figures/Utility"
)

target_link_libraries(
    figureslib
    PRIVATE
        myproject::build_options
        myproject::cxx_version
)

add_executable(figuresapp)

set_target_properties(figuresapp PROPERTIES OUTPUT_NAME "figures")

target_sources(
    figuresapp
    PRIVATE
        "app.cpp"
)

target_link_libraries(
    figuresapp
    PRIVATE
        figureslib
        myproject::build_options
        myproject::cxx_version
)

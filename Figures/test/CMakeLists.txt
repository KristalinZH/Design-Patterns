add_executable(unit-tests)

target_link_libraries(
    unit-tests
    PRIVATE
        figureslib
        Catch2::Catch2WithMain
        myproject::build_options
        myproject::cxx_version
)

target_sources(
    unit-tests
    PRIVATE
        "FigureTests/CircleTests.cpp"
        "FigureTests/RectangleTests.cpp"
        "FigureTests/TriangleTests.cpp"
        "FactoryTests/StringFigureFactoryTests.cpp"
        "FactoryTests/StreamFigureFactoryTests.cpp"
        "FactoryTests/FileFigureFactoryTests.cpp"
        "FactoryTests/RandomFigureFactoryTests.cpp"
        "RandomGeneratorsTests/Mt19937RandomGeneratorTests.cpp"
        "FactoryTests/AbstractFigureFactoryTests.cpp"
        "InputMethodTests/BuiltinInputMethodsTests.cpp"
        "FigureCatalogTests/FigureCatalogTests.cpp"
        "FigureCatalogTests/BuiltinFiguresTests.cpp"
)

catch_discover_tests(unit-tests ADD_TAGS_AS_LABELS)

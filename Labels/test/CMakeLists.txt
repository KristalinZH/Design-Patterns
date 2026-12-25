add_executable(unit-tests)

target_link_libraries(
    unit-tests
    PRIVATE
        labelslib
        labelsapp_lib
        Catch2::Catch2WithMain
        myproject::build_options
        myproject::cxx_version
)

target_sources(
    unit-tests
    PRIVATE
        "LabelsTests/SimpleLabelTests.cpp"
        "LabelsTests/RichLabelTests.cpp"
        "LabelsTests/LabelPrinterTests.cpp"
        "TransformationsTests/CapitalizeTransformationTests.cpp"
        "TransformationsTests/LeftTrimTransformationTests.cpp"
        "TransformationsTests/RightTrimTransformationTests.cpp"
        "TransformationsTests/NormalizeSpaceTransformationTests.cpp"
        "TransformationsTests/DecorateTransformationTests.cpp"
        "TransformationsTests/CensorTransformationTests.cpp"
        "TransformationsTests/ReplaceTransformationTests.cpp"
        "RandomGeneratorsTests/Mt19937RandomGeneratorTests.cpp"
        "DecoratorsTests/TextTransformationDecoratorTests.cpp"
        "DecoratorsTests/RandomTransformationDecoratorTests.cpp"
        "DecoratorsTests/CyclingTransformationsDecoratorTests.cpp"
        "DecoratorsTests/DecoratorRemovalTests.cpp"
        "TransformationsTests/CompositeTransformationTests.cpp"
        "LabelsTests/CustomLabelProxyTests.cpp"
        "LabelsTests/HelpLabelTests.cpp"
        "FactoriesTests/CensorTransformationFactoryTests.cpp"
        "AppTests/InteractiveLabelBuilderTests.cpp"
        "AppTests/LabelApplicationTests.cpp"
)

catch_discover_tests(unit-tests ADD_TAGS_AS_LABELS)
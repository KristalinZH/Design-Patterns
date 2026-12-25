add_library(labelslib STATIC)

set_target_properties(labelslib PROPERTIES OUTPUT_NAME "labelslib")

target_sources(
    labelslib
    PRIVATE
        "Labels/Label.hpp"
        "Labels/SimpleLabel.hpp"
        "Labels/RichLabel.hpp"
        "Labels/LabelPrinter.hpp"
        "Transformations/TextTransformation.hpp"
        "Transformations/CapitalizeTransformation.hpp"
        "Transformations/LeftTrimTransformation.hpp"
        "Transformations/RightTrimTransformation.hpp"
        "Transformations/NormalizeSpaceTransformation.hpp"
        "Transformations/DecorateTransformation.hpp"
        "Transformations/CensorTransformation.hpp"
        "Transformations/ReplaceTransformation.hpp"
        "RandomGenerators/RandomGenerator.hpp"
        "RandomGenerators/Mt19937RandomGenerator.hpp"
        "Decorators/LabelDecoratorBase.hpp"
        "Decorators/TextTransformationDecorator.hpp"
        "Decorators/RandomTransformationDecorator.hpp"
        "Decorators/CyclingTransformationsDecorator.hpp"
        "Transformations/CompositeTransformation.hpp"
        "Labels/CustomLabelProxy.hpp"
        "Labels/HelpLabel.hpp"
        "Factories/CensorTransformationFactory.hpp"

        "Labels/SimpleLabel.cpp"
        "Labels/RichLabel.cpp"
        "Labels/LabelPrinter.cpp"
        "Transformations/CapitalizeTransformation.cpp"
        "Transformations/LeftTrimTransformation.cpp"
        "Transformations/RightTrimTransformation.cpp"
        "Transformations/NormalizeSpaceTransformation.cpp"
        "Transformations/DecorateTransformation.cpp"
        "Transformations/CensorTransformation.cpp"
        "Transformations/ReplaceTransformation.cpp"
        "RandomGenerators/Mt19937RandomGenerator.cpp"
        "Decorators/LabelDecoratorBase.cpp"
        "Decorators/TextTransformationDecorator.cpp"
        "Decorators/RandomTransformationDecorator.cpp"
        "Decorators/CyclingTransformationsDecorator.cpp"
        "Transformations/CompositeTransformation.cpp"
        "Labels/CustomLabelProxy.cpp"
        "Labels/HelpLabel.cpp"
        "Factories/CensorTransformationFactory.cpp"
)

target_include_directories(
    labelslib
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(
    labelslib
    PRIVATE
        myproject::build_options
        myproject::cxx_version
)

add_library(labelsapp_lib STATIC)

set_target_properties(labelsapp_lib PROPERTIES OUTPUT_NAME "labelsapp_lib")

target_sources(
    labelsapp_lib
    PRIVATE
        "App/InteractiveLabelBuilder.hpp"
        "App/LabelApplication.hpp"
        "App/InteractiveLabelBuilder.cpp"
        "App/LabelApplication.cpp"
)

target_link_libraries(
    labelsapp_lib
    PUBLIC
        labelslib
    PRIVATE
        myproject::build_options
        myproject::cxx_version
)

add_executable(labelsapp)

set_target_properties(labelsapp PROPERTIES OUTPUT_NAME "labels")

target_sources(
    labelsapp
    PRIVATE
        "main.cpp"
)

target_link_libraries(
    labelsapp
    PRIVATE
        labelsapp_lib
        myproject::build_options
        myproject::cxx_version
)
#include "App/LabelApplication.hpp"
#include "App/InteractiveLabelBuilder.hpp"
#include "Factories/CensorTransformationFactory.hpp"
#include "RandomGenerators/Mt19937RandomGenerator.hpp"
#include <iostream>
#include <memory>

int main() {
    auto randomGenerator = std::make_shared<Mt19937RandomGenerator>();
    auto censorFactory = std::make_shared<CensorTransformationFactory>();

    InteractiveLabelBuilder builder(std::cin, std::cout, randomGenerator, censorFactory);
    LabelApplication app(builder, censorFactory, std::cin, std::cout);

    app.run();
    return 0;
}
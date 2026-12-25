#ifndef INTERACTIVE_LABEL_BUILDER_HPP
#define INTERACTIVE_LABEL_BUILDER_HPP

#include "Labels/Label.hpp"
#include "RandomGenerators/RandomGenerator.hpp"
#include "Transformations/TextTransformation.hpp"
#include "Factories/CensorTransformationFactory.hpp"
#include <istream>
#include <ostream>
#include <memory>
#include <string>
#include <vector>

class InteractiveLabelBuilder {
public:
    InteractiveLabelBuilder(
        std::istream& in,
        std::ostream& out,
        std::shared_ptr<RandomGenerator> randomGenerator,
        std::shared_ptr<CensorTransformationFactory> censorFactory
    );

    std::unique_ptr<Label> buildLabel();
    std::unique_ptr<Label> addDecorator(std::unique_ptr<Label> label);
    std::unique_ptr<Label> removeDecorator(std::unique_ptr<Label> label);
    std::shared_ptr<const TextTransformation> buildTransformation();

private:
    std::unique_ptr<Label> buildBaseLabel();
    std::unique_ptr<Label> wrapWithDecoratorByChoice(std::unique_ptr<Label> label, int choice);
    std::shared_ptr<const TextTransformation> createTransformationByChoice(int choice);
    std::vector<std::shared_ptr<const TextTransformation>> buildTransformationList();

    std::string readLine(const std::string& prompt);
    std::string readNonEmptyLine(const std::string& prompt);
    int readIntInRange(const std::string& prompt, int minValue, int maxValue);
    int readPositiveInt(const std::string& prompt);
    bool readYesNo(const std::string& prompt);

    std::istream& in;
    std::ostream& out;
    std::shared_ptr<RandomGenerator> randomGenerator;
    std::shared_ptr<CensorTransformationFactory> censorFactory;
};

#endif
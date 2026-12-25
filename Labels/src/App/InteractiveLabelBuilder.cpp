#include "Labels/HelpLabel.hpp"
#include "Labels/RichLabel.hpp"
#include "Labels/SimpleLabel.hpp"
#include "Labels/CustomLabelProxy.hpp"
#include "InteractiveLabelBuilder.hpp"
#include "Decorators/LabelDecoratorBase.hpp"
#include "Decorators/TextTransformationDecorator.hpp"
#include "Decorators/RandomTransformationDecorator.hpp"
#include "Decorators/CyclingTransformationsDecorator.hpp"
#include "Transformations/ReplaceTransformation.hpp"
#include "Transformations/DecorateTransformation.hpp"
#include "Transformations/LeftTrimTransformation.hpp"
#include "Transformations/CompositeTransformation.hpp"
#include "Transformations/RightTrimTransformation.hpp"
#include "Transformations/CapitalizeTransformation.hpp"
#include "Transformations/NormalizeSpaceTransformation.hpp"
#include <stdexcept>
#include <cstddef>
#include <sstream>
#include <utility>
#include <cctype>

namespace {

bool tryParseInt(const std::string& text, int& outValue) {
    std::istringstream iss(text);
    int value = 0;
    char trailing = '\0';
    if (!(iss >> value) || (iss >> trailing)) {
        return false;
    }
    outValue = value;
    return true;
}

std::string trimAndLower(const std::string& text) {
    std::size_t start = 0;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start])) != 0) {
        ++start;
    }

    std::size_t end = text.size();
    while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1])) != 0) {
        --end;
    }

    std::string result;
    result.reserve(end - start);
    for (std::size_t i = start; i < end; ++i) {
        result.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(text[i]))));
    }
    return result;
}

}

InteractiveLabelBuilder::InteractiveLabelBuilder(
    std::istream& in,
    std::ostream& out,
    std::shared_ptr<RandomGenerator> randomGenerator,
    std::shared_ptr<CensorTransformationFactory> censorFactory
)
    : in(in),
      out(out),
      randomGenerator(std::move(randomGenerator)),
      censorFactory(std::move(censorFactory)) 
{
    if (!this->randomGenerator) {
        throw std::invalid_argument("InteractiveLabelBuilder randomGenerator cannot be null.");
    }
    if (!this->censorFactory) {
        throw std::invalid_argument("InteractiveLabelBuilder censorFactory cannot be null.");
    }
}

std::unique_ptr<Label> InteractiveLabelBuilder::buildLabel() {
    std::unique_ptr<Label> label = buildBaseLabel();

    while (true) {
        out << "Add a decorator?\n"
            << "  0. No / Done\n"
            << "  1. Single transformation decorator\n"
            << "  2. Random transformation decorator\n"
            << "  3. Cycling transformations decorator\n";

        const int choice = readIntInRange("Choice [0-3]: ", 0, 3);
        if (choice == 0) {
            break;
        }
        label = wrapWithDecoratorByChoice(std::move(label), choice);
    }

    if (readYesNo("Add help text? [y/N]: ")) {
        std::string helpText = readLine("Enter help text: ");
        label = std::make_unique<HelpLabel>(std::move(label), std::move(helpText));
    }

    return label;
}

std::unique_ptr<Label> InteractiveLabelBuilder::addDecorator(std::unique_ptr<Label> label) {
    if (!label) {
        throw std::invalid_argument("Cannot add decorator to a null label.");
    }

    out << "Choose a decorator to add:\n"
        << "  1. Single transformation decorator\n"
        << "  2. Random transformation decorator\n"
        << "  3. Cycling transformations decorator\n";

    const int choice = readIntInRange("Choice [1-3]: ", 1, 3);
    return wrapWithDecoratorByChoice(std::move(label), choice);
}

std::unique_ptr<Label> InteractiveLabelBuilder::removeDecorator(std::unique_ptr<Label> label) {
    if (!label) {
        return label;
    }

    out << "Choose a decorator to remove:\n"
        << "  1. Single transformation decorator (match by transformation)\n"
        << "  2. Random transformation decorator (first occurrence)\n"
        << "  3. Cycling transformations decorator (first occurrence)\n";

    const int choice = readIntInRange("Choice [1-3]: ", 1, 3);

    if (choice == 1) {
        auto transformation = buildTransformation();
        TextTransformationDecorator target(
            std::make_unique<SimpleLabel>(""),
            std::move(transformation)
        );
        return LabelDecoratorBase::removeDecoratorFrom(std::move(label), target);
    }

    if (choice == 2) {
        return LabelDecoratorBase::removeDecoratorByTypeFrom<RandomTransformationDecorator>(
            std::move(label)
        );
    }

    return LabelDecoratorBase::removeDecoratorByTypeFrom<CyclingTransformationsDecorator>(
        std::move(label)
    );
}

std::shared_ptr<const TextTransformation> InteractiveLabelBuilder::buildTransformation() {
    out << "Choose a transformation:\n"
        << "  1. Capitalize\n"
        << "  2. LeftTrim\n"
        << "  3. RightTrim\n"
        << "  4. NormalizeSpace\n"
        << "  5. Decorate\n"
        << "  6. Censor\n"
        << "  7. Replace\n"
        << "  8. Composite\n";

    const int choice = readIntInRange("Choice [1-8]: ", 1, 8);
    return createTransformationByChoice(choice);
}

std::unique_ptr<Label> InteractiveLabelBuilder::buildBaseLabel() {
    out << "Choose label type:\n"
        << "  1. SimpleLabel\n"
        << "  2. RichLabel\n"
        << "  3. CustomLabelProxy\n";

    const int choice = readIntInRange("Choice [1-3]: ", 1, 3);

    if (choice == 1) {
        std::string text = readLine("Enter label text: ");
        return std::make_unique<SimpleLabel>(std::move(text));
    }

    if (choice == 2) {
        std::string text = readLine("Enter label text: ");
        std::string color = readNonEmptyLine("Enter color: ");
        std::string fontName = readNonEmptyLine("Enter font name: ");
        const int fontSize = readPositiveInt("Enter font size: ");
        return std::make_unique<RichLabel>(
            std::move(text),
            std::move(color),
            std::move(fontName),
            fontSize
        );
    }

    if (readYesNo("Enable timeout for CustomLabelProxy? [y/N]: ")) {
        const int timeout = readPositiveInt("Enter timeout (positive integer): ");
        return std::make_unique<CustomLabelProxy>(static_cast<std::size_t>(timeout), in, out);
    }

    return std::make_unique<CustomLabelProxy>(in, out);
}

std::unique_ptr<Label> InteractiveLabelBuilder::wrapWithDecoratorByChoice(std::unique_ptr<Label> label, int choice) {
    if (choice == 1) {
        auto transformation = buildTransformation();
        return std::make_unique<TextTransformationDecorator>(
            std::move(label),
            std::move(transformation)
        );
    }

    auto transformations = buildTransformationList();
    if (choice == 2) {
        return std::make_unique<RandomTransformationDecorator>(
            std::move(label),
            std::move(transformations),
            randomGenerator
        );
    }

    return std::make_unique<CyclingTransformationsDecorator>(
        std::move(label),
        std::move(transformations)
    );
}

std::shared_ptr<const TextTransformation> InteractiveLabelBuilder::createTransformationByChoice(int choice) {
    switch (choice) {
        case 1:
            return std::make_shared<CapitalizeTransformation>();
        case 2:
            return std::make_shared<LeftTrimTransformation>();
        case 3:
            return std::make_shared<RightTrimTransformation>();
        case 4:
            return std::make_shared<NormalizeSpaceTransformation>();
        case 5:
            return std::make_shared<DecorateTransformation>();
        case 6: {
            std::string word = readLine("Enter word to censor: ");
            return censorFactory->create(word);
        }
        case 7: {
            std::string from = readLine("Enter text to replace: ");
            std::string to = readLine("Enter replacement text: ");
            return std::make_shared<ReplaceTransformation>(std::move(from), std::move(to));
        }
        case 8: {
            out << "Building CompositeTransformation (add transformations in order):\n";
            auto transformations = buildTransformationList();
            return std::make_shared<CompositeTransformation>(std::move(transformations));
        }
        default:
            throw std::invalid_argument("Unsupported transformation choice.");
    }
}

std::vector<std::shared_ptr<const TextTransformation>> InteractiveLabelBuilder::buildTransformationList() {
    std::vector<std::shared_ptr<const TextTransformation>> transformations;

    while (true) {
        out << "Add a transformation to the list:\n"
            << "  0. Done\n"
            << "  1. Capitalize\n"
            << "  2. LeftTrim\n"
            << "  3. RightTrim\n"
            << "  4. NormalizeSpace\n"
            << "  5. Decorate\n"
            << "  6. Censor\n"
            << "  7. Replace\n"
            << "  8. Composite\n";

        const int choice = readIntInRange("Choice [0-8]: ", 0, 8);
        if (choice == 0) {
            break;
        }
        transformations.push_back(createTransformationByChoice(choice));
    }

    return transformations;
}

std::string InteractiveLabelBuilder::readLine(const std::string& prompt) {
    out << prompt;
    std::string line;
    if (!std::getline(in, line)) {
        throw std::runtime_error("Unexpected end of input stream.");
    }
    return line;
}

std::string InteractiveLabelBuilder::readNonEmptyLine(const std::string& prompt) {
    while (true) {
        std::string line = readLine(prompt);
        if (!line.empty()) {
            return line;
        }
        out << "Value cannot be empty. Please try again.\n";
    }
}

int InteractiveLabelBuilder::readIntInRange(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        std::string line = readLine(prompt);
        int value = 0;
        if (tryParseInt(line, value) && value >= minValue && value <= maxValue) {
            return value;
        }
        out << "Invalid choice. Enter an integer between " << minValue << " and " << maxValue << ".\n";
    }
}

int InteractiveLabelBuilder::readPositiveInt(const std::string& prompt) {
    while (true) {
        std::string line = readLine(prompt);
        int value = 0;
        if (tryParseInt(line, value) && value > 0) {
            return value;
        }
        out << "Invalid number. Enter a positive integer.\n";
    }
}

bool InteractiveLabelBuilder::readYesNo(const std::string& prompt) {
    const std::string answer = trimAndLower(readLine(prompt));
    return answer == "y" || answer == "yes";
}
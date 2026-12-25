#include "LabelApplication.hpp"
#include "Labels/HelpLabel.hpp"
#include "Labels/LabelPrinter.hpp"
#include <stdexcept>
#include <sstream>
#include <utility>
#include <string>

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

}

LabelApplication::LabelApplication(
    InteractiveLabelBuilder& builder,
    std::shared_ptr<const CensorTransformationFactory> censorFactory,
    std::istream& in,
    std::ostream& out
)
    : builder(builder),
      censorFactory(std::move(censorFactory)),
      in(in),
      out(out) {
    if (!this->censorFactory) {
        throw std::invalid_argument("LabelApplication censorFactory cannot be null.");
    }
}

void LabelApplication::run() {
    while (true) {
        out << "\n=== Labels Menu ===\n"
            << "1. Create new label\n"
            << "2. Print a label\n"
            << "3. Add decorator to a label\n"
            << "4. Remove decorator from a label\n"
            << "5. Show flyweight censor cache count\n"
            << "0. Exit\n"
            << "Select option [0-5]: ";

        std::string line;
        if (!std::getline(in, line)) {
            break;
        }

        int choice = -1;
        if (!tryParseInt(line, choice) || choice < 0 || choice > 5) {
            out << "Invalid option. Please choose between 0 and 5.\n";
            continue;
        }

        if (choice == 0) {
            break;
        }

        try {
            switch (choice) {
                case 1:
                    handleCreateLabel();
                    break;
                case 2:
                    handlePrintLabel();
                    break;
                case 3:
                    handleAddDecorator();
                    break;
                case 4:
                    handleRemoveDecorator();
                    break;
                case 5:
                    handleShowCacheCount();
                    break;
                default:
                    break;
            }
        } catch (const std::runtime_error& ex) {
            out << "Error: " << ex.what() << '\n';
            if (in.eof()) {
                break;
            }
        }
    }
}

std::optional<std::size_t> LabelApplication::selectLabelIndex() {
    if (labels.empty()) {
        out << "No labels created yet.\n";
        return std::nullopt;
    }

    while (true) {
        out << "Select label number [1-" << labels.size() << "]: ";
        std::string line;
        if (!std::getline(in, line)) {
            throw std::runtime_error("Unexpected end of input stream.");
        }

        int index = 0;
        if (tryParseInt(line, index) && index >= 1 &&
            static_cast<std::size_t>(index) <= labels.size()) {
            return static_cast<std::size_t>(index - 1);
        }
        out << "Invalid label number.\n";
    }
}

void LabelApplication::handleCreateLabel() {
    std::unique_ptr<Label> label = builder.buildLabel();
    labels.push_back(std::move(label));
    out << "Created label #" << labels.size() << ".\n";
}

void LabelApplication::handlePrintLabel() {
    const auto index = selectLabelIndex();
    if (!index.has_value()) {
        return;
    }

    Label& label = *labels[*index];
    if (auto* helpLabel = dynamic_cast<HelpLabel*>(&label)) {
        LabelPrinter::printWithHelpText(*helpLabel, out);
    } else {
        LabelPrinter::print(label, out);
    }
}

void LabelApplication::handleAddDecorator() {
    const auto index = selectLabelIndex();
    if (!index.has_value()) {
        return;
    }

    if (dynamic_cast<HelpLabel*>(labels[*index].get()) != nullptr) {
        out << "Cannot add decorators to a HelpLabel after wrapping.\n";
        return;
    }

    labels[*index] = builder.addDecorator(std::move(labels[*index]));
    out << "Decorator added to label #" << (*index + 1) << ".\n";
}

void LabelApplication::handleRemoveDecorator() {
    const auto index = selectLabelIndex();
    if (!index.has_value()) {
        return;
    }

    if (dynamic_cast<HelpLabel*>(labels[*index].get()) != nullptr) {
        out << "Cannot remove decorators from a HelpLabel after wrapping.\n";
        return;
    }

    labels[*index] = builder.removeDecorator(std::move(labels[*index]));
    out << "Decorator removal processed for label #" << (*index + 1) << ".\n";
}

void LabelApplication::handleShowCacheCount() const {
    out << "Cached flyweight censor transformations: " << censorFactory->getCachedCount() << '\n';
}
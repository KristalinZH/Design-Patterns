#include <limits>
#include <memory>
#include <string>
#include <vector>
#include <sstream>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <optional>
#include <stdexcept>

#include "Figure.hpp"
#include "FigureCatalog.hpp"
#include "FigureFactory.hpp"
#include "BuiltinFigures.hpp"
#include "AbstractFigureFactory.hpp"
#include "BuiltinInputMethods.hpp"

namespace {

std::string trim(const std::string& text) {
    const std::size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    const std::size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

long long parse_whole_integer(const std::string& line, const std::string& error_message) {
    std::istringstream input(line);
    long long value = 0;
    char extra = '\0';

    if (!(input >> value) || (input >> extra)) {
        throw std::invalid_argument(error_message);
    }

    return value;
}

std::unique_ptr<FigureFactory> choose_figure_factory(
    const AbstractFigureFactory& abstract_factory
) {
    while (true) {
        std::cout << "\nAvailable input methods:\n";
        for (const std::string& usage : abstract_factory.available_methods()) {
            std::cout << "  - " << usage << '\n';
        }
        std::cout << "Enter input method: ";

        std::string line;
        if (!std::getline(std::cin, line)) {
            return nullptr;
        }

        try {
            return abstract_factory.create_factory(line);
        } catch (const std::exception& ex) {
            std::cerr << "Error: " << ex.what() << "\nPlease try again.\n";
        }
    }
}

std::optional<std::size_t> read_figure_count() {
    while (true) {
        std::cout << "How many figures do you want to read? ";

        std::string line;
        if (!std::getline(std::cin, line)) {
            return std::nullopt;
        }

        try {
            const long long count = parse_whole_integer(line, "Invalid figure count");

            if (count < 0) {
                throw std::invalid_argument("Figure count cannot be negative");
            }

            if (static_cast<unsigned long long>(count) > std::numeric_limits<std::size_t>::max()) {
                throw std::out_of_range("Figure count is too large");
            }

            return static_cast<std::size_t>(count);
        } catch (const std::exception& ex) {
            std::cerr << "Error: " << ex.what() << "\nPlease try again.\n";
        }
    }
}

std::vector<std::unique_ptr<Figure>> read_figures(
    FigureFactory& factory,
    std::size_t count
) {
    std::vector<std::unique_ptr<Figure>> figures;

    while (figures.size() < count) {
        std::cout << "Reading figure " << (figures.size() + 1) << " of " << count << "...\n";

        try {
            figures.push_back(factory.create());
        } catch (const std::out_of_range& ex) {
            std::cerr << "Stopped reading: " << ex.what() << '\n';
            break;
        } catch (const std::invalid_argument& ex) {
            std::cerr << "Invalid figure: " << ex.what() << '\n';
        } catch (const std::overflow_error& ex) {
            std::cerr << "Invalid figure: " << ex.what() << '\n';
        } catch (const std::runtime_error& ex) {
            std::cerr << "Cannot continue reading figures: " << ex.what() << '\n';
            break;
        }
    }

    return figures;
}

void write_figures(
    const std::vector<std::unique_ptr<Figure>>& figures,
    std::ostream& output
) {
    for (const auto& figure : figures) {
        output << figure->to_string() << '\n';
    }
}

std::size_t read_index(std::size_t figures_count) {
    std::cout << "Enter figure index (1-" << figures_count << "): ";

    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Failed to read index");
    }

    const long long index = parse_whole_integer(line, "Invalid index");

    if (index <= 0) {
        throw std::invalid_argument("Index must be positive");
    }

    if (static_cast<unsigned long long>(index) > figures_count) {
        throw std::out_of_range("Figure index does not exist");
    }

    return static_cast<std::size_t>(index - 1);
}

void save_figures(const std::vector<std::unique_ptr<Figure>>& figures) {
    std::cout << "Enter output filename: ";

    std::string filename;
    if (!std::getline(std::cin, filename)) {
        throw std::runtime_error("Failed to read output filename");
    }

    filename = trim(filename);
    if (filename.empty()) {
        throw std::invalid_argument("Filename cannot be empty");
    }

    std::ofstream output(filename);
    if (!output.is_open()) {
        throw std::runtime_error("Failed to open output file: " + filename);
    }

    write_figures(figures, output);

    if (!output) {
        throw std::runtime_error("Failed to write figures to file");
    }

    std::cout << "Figures saved successfully.\n";
}

void run_menu(std::vector<std::unique_ptr<Figure>>& figures) {
    while (true) {
        std::cout << "\n========== MENU ==========\n";
        std::cout << "1. List figures\n";
        std::cout << "2. Clone figure\n";
        std::cout << "3. Delete figure\n";
        std::cout << "4. Save figures to file\n";
        std::cout << "5. Exit\n";
        std::cout << "Your choice: ";

        std::string command;
        if (!std::getline(std::cin, command)) {
            break;
        }

        command = trim(command);

        try {
            if (command == "1") {
                if (figures.empty()) {
                    std::cout << "There are no figures.\n";
                } else {
                    write_figures(figures, std::cout);
                }
            } else if (command == "2") {
                if (figures.empty()) {
                    std::cout << "There are no figures to clone.\n";
                    continue;
                }

                const std::size_t index = read_index(figures.size());
                figures.push_back(figures[index]->clone());
                std::cout << "Figure cloned successfully.\n";
            } else if (command == "3") {
                if (figures.empty()) {
                    std::cout << "There are no figures to delete.\n";
                    continue;
                }

                const std::size_t index = read_index(figures.size());
                figures.erase(figures.begin() + static_cast<std::ptrdiff_t>(index));
                std::cout << "Figure deleted successfully.\n";
            } else if (command == "4") {
                save_figures(figures);
            } else if (command == "5") {
                break;
            } else {
                std::cout << "Unknown command.\n";
            }
        } catch (const std::exception& ex) {
            std::cerr << "Error: " << ex.what() << '\n';
            if (std::cin.eof()) {
                break;
            }
        }
    }
}

}

int main() {
    try {
        const FigureCatalog catalog = create_builtin_figure_catalog();
        const AbstractFigureFactory abstract_factory = create_builtin_abstract_factory(catalog);

        auto figure_factory = choose_figure_factory(abstract_factory);
        if (!figure_factory) {
            return 0;
        }

        const std::optional<std::size_t> count = read_figure_count();
        if (!count.has_value()) {
            return 0;
        }

        std::vector<std::unique_ptr<Figure>> figures = read_figures(*figure_factory, *count);
        std::cout << "\nSuccessfully read " << figures.size() << " figures.\n";

        run_menu(figures);
        std::cout << "Goodbye!\n";
    } catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}
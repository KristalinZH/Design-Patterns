#include <cctype>
#include <cstddef>
#include <sstream>
#include <utility>
#include <stdexcept>
#include <algorithm>

#include "AbstractFigureFactory.hpp"

std::string AbstractFigureFactory::normalize_name(const std::string& name) {
    std::string normalized = name;
    std::transform(
        normalized.begin(),
        normalized.end(),
        normalized.begin(),
        [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); }
    );
    return normalized;
}

bool AbstractFigureFactory::contains_whitespace(const std::string& text) {
    return std::any_of(
        text.begin(),
        text.end(),
        [](unsigned char ch) { return std::isspace(ch) != 0; }
    );
}

void AbstractFigureFactory::trim_trailing_whitespace(std::string& text) {
    const std::size_t last = text.find_last_not_of(" \t\r\n");
    if (last == std::string::npos) {
        text.clear();
    } else {
        text.erase(last + 1);
    }
}

void AbstractFigureFactory::register_method(const std::string& name, const std::string& usage, FactoryCreator creator) {
    if (name.empty() || contains_whitespace(name)) {
        throw std::invalid_argument("Input method name must be a single non-empty word");
    }

    if (usage.empty()) {
        throw std::invalid_argument("Input method usage description cannot be empty");
    }

    if (!creator) {
        throw std::invalid_argument("Input method creator cannot be empty");
    }

    const std::string key = normalize_name(name);

    const auto [it, inserted] = methods.emplace(
        key,
        MethodEntry{usage, std::move(creator)}
    );

    if (!inserted) {
        throw std::invalid_argument("Input method is already registered: " + name);
    }
}

std::unique_ptr<FigureFactory> AbstractFigureFactory::create_factory(const std::string& input_line) const {
    std::istringstream input(input_line);

    std::string raw_method_name;
    if (!(input >> raw_method_name)) {
        throw std::invalid_argument("Input method cannot be empty");
    }

    std::string args;
    if (std::getline(input >> std::ws, args)) {
        trim_trailing_whitespace(args);
    }

    const std::string key = normalize_name(raw_method_name);
    const auto it = methods.find(key);

    if (it == methods.end()) {
        throw std::invalid_argument("Unknown input method: " + raw_method_name);
    }

    return it->second.creator(args);
}

std::vector<std::string> AbstractFigureFactory::available_methods() const {
    std::vector<std::string> usages;
    usages.reserve(methods.size());

    for (const auto& [name, entry] : methods) {
        usages.push_back(entry.usage);
    }

    return usages;
}

bool AbstractFigureFactory::empty() const {
    return methods.empty();
}

std::size_t AbstractFigureFactory::size() const {
    return methods.size();
}
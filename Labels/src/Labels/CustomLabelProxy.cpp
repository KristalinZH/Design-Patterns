#include "CustomLabelProxy.hpp"
#include <stdexcept>
#include <utility>
#include <cctype>

CustomLabelProxy::CustomLabelProxy(std::istream& in, std::ostream& out)
    : in(in),
      out(out),
      timeout(std::nullopt) {}

CustomLabelProxy::CustomLabelProxy(std::size_t timeout, std::istream& in, std::ostream& out)
    : in(in),
      out(out),
      timeout(timeout) 
{
    if (timeout == 0) {
        throw std::invalid_argument("CustomLabelProxy timeout must be greater than zero.");
    }
}

std::string CustomLabelProxy::getText() {
    if (!realLabel) {
        std::string text = readTextFromInput("Enter label text: ");
        realLabel = std::make_unique<SimpleLabel>(std::move(text));
        requestsSinceRefresh = 1;
        return realLabel->getText();
    }

    if (timeout.has_value()) {
        if (requestsSinceRefresh >= *timeout) {
            if (askToChangeText()) {
                std::string newText = readTextFromInput("Enter new label text: ");
                realLabel = std::make_unique<SimpleLabel>(std::move(newText));
            }
            requestsSinceRefresh = 1;
            return realLabel->getText();
        }
        ++requestsSinceRefresh;
    }

    return realLabel->getText();
}

std::string CustomLabelProxy::readTextFromInput(const std::string& prompt) {
    out << prompt;
    std::string line;
    if (!std::getline(in, line)) {
        throw std::runtime_error("Failed to read label text from input stream.");
    }
    return line;
}

bool CustomLabelProxy::askToChangeText() {
    out << "Label text timed out (current: \"" << realLabel->getText()
        << "\"). Change it? [y/N]: ";

    std::string answer;
    if (!std::getline(in, answer)) {
        return false;
    }

    std::size_t start = 0;
    while (start < answer.size() && std::isspace(static_cast<unsigned char>(answer[start])) != 0) {
        ++start;
    }

    std::size_t end = answer.size();
    while (end > start && std::isspace(static_cast<unsigned char>(answer[end - 1])) != 0) {
        --end;
    }

    std::string normalized;
    normalized.reserve(end - start);
    for (std::size_t i = start; i < end; ++i) {
        normalized.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(answer[i]))));
    }

    return normalized == "y" || normalized == "yes";
}
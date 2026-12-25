#ifndef CUSTOM_LABEL_PROXY_HPP
#define CUSTOM_LABEL_PROXY_HPP

#include "SimpleLabel.hpp"
#include "Label.hpp"
#include <iostream>
#include <optional>
#include <cstddef>
#include <istream>
#include <ostream>
#include <string>
#include <memory>


class CustomLabelProxy final : public Label {
public:
    explicit CustomLabelProxy(std::istream& in = std::cin, std::ostream& out = std::cout);
    explicit CustomLabelProxy(
        std::size_t timeout,
        std::istream& in = std::cin,
        std::ostream& out = std::cout
    );

    std::string getText() override;

private:
    std::string readTextFromInput(const std::string& prompt);
    bool askToChangeText();

    std::istream& in;
    std::ostream& out;
    std::optional<std::size_t> timeout;
    std::unique_ptr<SimpleLabel> realLabel;
    std::size_t requestsSinceRefresh = 0;
};

#endif
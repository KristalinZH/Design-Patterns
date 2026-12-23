#include "SimpleLabel.hpp"
#include <utility>

SimpleLabel::SimpleLabel(std::string value) : value(std::move(value)) {}

std::string SimpleLabel::getText() {
    return value;
}
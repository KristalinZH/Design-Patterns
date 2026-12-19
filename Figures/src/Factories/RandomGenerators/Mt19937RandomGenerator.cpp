#include <cmath>
#include <stdexcept>

#include "Mt19937RandomGenerator.hpp"

Mt19937RandomGenerator::Mt19937RandomGenerator(std::uint32_t seed) : engine(seed) {}

std::size_t Mt19937RandomGenerator::next_index(std::size_t max_inclusive) {
    std::uniform_int_distribution<std::size_t> distribution(0, max_inclusive);
    return distribution(engine);
}

double Mt19937RandomGenerator::next_double(double min_value, double max_value) {
    if (!std::isfinite(min_value) || !std::isfinite(max_value)) {
        throw std::invalid_argument("Random bounds must be finite");
    }

    if (min_value > max_value) {
        throw std::invalid_argument("Minimum bound cannot exceed maximum bound");
    }

    if (min_value == max_value) {
        return min_value;
    }

    std::uniform_real_distribution<double> distribution(min_value, max_value);
    return distribution(engine);
}
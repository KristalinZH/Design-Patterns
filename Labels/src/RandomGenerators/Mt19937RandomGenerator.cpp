#include "Mt19937RandomGenerator.hpp"
#include <stdexcept>

Mt19937RandomGenerator::Mt19937RandomGenerator() : engine(std::random_device{}()) {}

Mt19937RandomGenerator::Mt19937RandomGenerator(std::uint32_t seed) : engine(seed) {}

std::size_t Mt19937RandomGenerator::nextIndex(std::size_t bound) {
    if (bound == 0) {
        throw std::invalid_argument("Random index bound must be greater than zero.");
    }

    std::uniform_int_distribution<std::size_t> distribution(0, bound - 1);
    return distribution(engine);
}
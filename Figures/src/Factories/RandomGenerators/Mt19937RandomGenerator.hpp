#ifndef MT19937_RANDOM_GENERATOR_HPP
#define MT19937_RANDOM_GENERATOR_HPP

#include <random>
#include <cstddef>
#include <cstdint>

#include "RandomGenerator.hpp"

class Mt19937RandomGenerator : public RandomGenerator {
public:
    explicit Mt19937RandomGenerator(std::uint32_t seed = std::random_device{}());

    std::size_t next_index(std::size_t max_inclusive) override;
    double next_double(double min_value, double max_value) override;

private:
    std::mt19937 engine;
};

#endif
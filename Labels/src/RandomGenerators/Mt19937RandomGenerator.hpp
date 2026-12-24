#ifndef MT19937_RANDOM_GENERATOR_HPP
#define MT19937_RANDOM_GENERATOR_HPP

#include "RandomGenerator.hpp"
#include <cstddef>
#include <cstdint>
#include <random>

class Mt19937RandomGenerator final : public RandomGenerator {
public:
    Mt19937RandomGenerator();
    explicit Mt19937RandomGenerator(std::uint32_t seed);

    std::size_t nextIndex(std::size_t bound) override;

private:
    std::mt19937 engine;
};

#endif
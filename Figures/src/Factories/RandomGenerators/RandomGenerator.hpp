#ifndef RANDOM_GENERATOR_HPP
#define RANDOM_GENERATOR_HPP

#include <cstddef>

class RandomGenerator {
public:
    virtual std::size_t next_index(std::size_t max_inclusive) = 0;
    virtual double next_double(double min_value, double max_value) = 0;
    virtual ~RandomGenerator() = default;
};

#endif
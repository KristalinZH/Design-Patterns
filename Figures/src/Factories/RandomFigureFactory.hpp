#ifndef RANDOM_FIGURE_FACTORY_HPP
#define RANDOM_FIGURE_FACTORY_HPP

#include <cstddef>
#include <cstdint>
#include <memory>
#include <random>

#include "FigureCatalog.hpp"
#include "FigureFactory.hpp"
#include "RandomGenerator.hpp"

class RandomFigureFactory : public FigureFactory {
public:
    static constexpr double default_min_dimension = 1.0;
    static constexpr double default_max_dimension = 100.0;
    static constexpr std::size_t default_max_attempts = 100;

    explicit RandomFigureFactory(
        const FigureCatalog& catalog,
        double min_dimension = default_min_dimension,
        double max_dimension = default_max_dimension,
        std::uint32_t seed = std::random_device{}(),
        std::size_t max_attempts = default_max_attempts
    );

    RandomFigureFactory(
        const FigureCatalog& catalog,
        std::unique_ptr<RandomGenerator> generator,
        double min_dimension = default_min_dimension,
        double max_dimension = default_max_dimension,
        std::size_t max_attempts = default_max_attempts
    );

    RandomFigureFactory(const RandomFigureFactory&) = delete;
    RandomFigureFactory& operator=(const RandomFigureFactory&) = delete;

    RandomFigureFactory(RandomFigureFactory&&) = delete;
    RandomFigureFactory& operator=(RandomFigureFactory&&) = delete;

    ~RandomFigureFactory() override = default;

    std::unique_ptr<Figure> create() override;

private:
    const FigureCatalog& catalog;
    std::unique_ptr<RandomGenerator> generator;
    double min_dimension;
    double max_dimension;
    std::size_t max_attempts;
};

#endif
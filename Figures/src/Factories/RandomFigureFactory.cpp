#include <cmath>
#include <string>
#include <vector>
#include <utility>
#include <iterator>
#include <stdexcept>
#include "RandomFigureFactory.hpp"
#include "Mt19937RandomGenerator.hpp"

RandomFigureFactory::RandomFigureFactory(
    const FigureCatalog& _catalog,
    double _min_dimension,
    double _max_dimension,
    std::uint32_t seed,
    std::size_t _max_attempts
)
    : RandomFigureFactory(
          _catalog,
          std::make_unique<Mt19937RandomGenerator>(seed),
          _min_dimension,
          _max_dimension,
          _max_attempts
      ) {}

RandomFigureFactory::RandomFigureFactory(
    const FigureCatalog& _catalog,
    std::unique_ptr<RandomGenerator> _generator,
    double _min_dimension,
    double _max_dimension,
    std::size_t _max_attempts
)
    : catalog(_catalog),
      generator(std::move(_generator)),
      min_dimension(_min_dimension),
      max_dimension(_max_dimension),
      max_attempts(_max_attempts) {
    if (!generator) {
        throw std::invalid_argument("Random generator cannot be null");
    }

    if (!std::isfinite(min_dimension) || !std::isfinite(max_dimension)) {
        throw std::invalid_argument("Dimension bounds must be finite");
    }

    if (min_dimension <= 0.0) {
        throw std::invalid_argument("Minimum dimension must be positive");
    }

    if (min_dimension > max_dimension) {
        throw std::invalid_argument("Minimum dimension cannot exceed maximum dimension");
    }

    if (max_attempts == 0) {
        throw std::invalid_argument("Max attempts must be at least 1");
    }
}

std::unique_ptr<Figure> RandomFigureFactory::create() {
    if (catalog.empty()) {
        throw std::runtime_error("No figure types registered");
    }

    const std::size_t type_count = catalog.size();
    const std::size_t selected_index = generator->next_index(type_count - 1);

    if (selected_index >= type_count) {
        throw std::out_of_range("Random generator returned an out-of-range figure index");
    }

    auto it = catalog.entries().begin();
    std::advance(it, static_cast<std::ptrdiff_t>(selected_index));

    const std::string& type_name = it->first;
    const FigureCatalog::Descriptor& descriptor = it->second;

    std::vector<double> parameters(descriptor.parameter_count);
    std::string last_error;

    for (std::size_t attempt = 0; attempt < max_attempts; ++attempt) {
        for (double& parameter : parameters) {
            parameter = generator->next_double(min_dimension, max_dimension);
        }

        try {
            return descriptor.creator(parameters);
        } catch (const std::exception& ex) {
            last_error = ex.what();
        }
    }

    throw std::runtime_error(
        "Failed to generate valid " + type_name + " after " + std::to_string(max_attempts) + " attempts: " + last_error
    );
}
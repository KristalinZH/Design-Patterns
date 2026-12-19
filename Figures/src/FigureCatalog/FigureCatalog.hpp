#ifndef FIGURE_CATALOG_HPP
#define FIGURE_CATALOG_HPP

#include <type_traits>
#include <functional>
#include <stdexcept>
#include <cstddef>
#include <utility>
#include <vector>
#include <memory>
#include <string>
#include <map>
#include "Figure.hpp"

class FigureCatalog {
public:
    using Creator = std::function<std::unique_ptr<Figure>(const std::vector<double>&)>;

    struct Descriptor {
        std::size_t parameter_count;
        Creator creator;
    };

    void register_figure(const std::string& name, std::size_t parameter_count, Creator creator);

    template <typename TFigure, std::size_t Arity>
    void register_figure(const std::string& name) {
        static_assert(std::is_base_of_v<Figure, TFigure>, "Registered type must inherit from Figure");

        register_figure(name, Arity, [](const std::vector<double>& params) {
            if (params.size() != Arity) {
                throw std::invalid_argument("Invalid number of parameters for figure");
            }
            return create_with_params<TFigure>(params, std::make_index_sequence<Arity>{});
        });
    }

    const Descriptor* find(const std::string& name) const;
    const std::map<std::string, Descriptor>& entries() const;

    bool empty() const;
    std::size_t size() const;

private:
    template <typename TFigure, std::size_t... Indices>
    static std::unique_ptr<Figure> create_with_params(const std::vector<double>& params, std::index_sequence<Indices...>) {
        return std::make_unique<TFigure>(params[Indices]...);
    }

    std::map<std::string, Descriptor> descriptors;
};

#endif
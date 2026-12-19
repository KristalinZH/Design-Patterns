#ifndef ABSTRACT_FIGURE_FACTORY_HPP
#define ABSTRACT_FIGURE_FACTORY_HPP

#include <map>
#include <memory>
#include <string>
#include <vector>
#include <functional>

#include "FigureFactory.hpp"

class AbstractFigureFactory {
public:
    using FactoryCreator = std::function<std::unique_ptr<FigureFactory>(const std::string& args)>;

    void register_method(const std::string& name,const std::string& usage,FactoryCreator creator);

    std::unique_ptr<FigureFactory> create_factory(const std::string& input_line) const;

    std::vector<std::string> available_methods() const;

    bool empty() const;
    std::size_t size() const;

private:
    struct MethodEntry {
        std::string usage;
        FactoryCreator creator;
    };

    static std::string normalize_name(const std::string& name);
    static bool contains_whitespace(const std::string& text);
    static void trim_trailing_whitespace(std::string& text);

    std::map<std::string, MethodEntry> methods;
};

#endif
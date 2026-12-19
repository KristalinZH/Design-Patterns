#include <stdexcept>
#include <utility>

#include "FigureCatalog.hpp"

void FigureCatalog::register_figure(const std::string& name, std::size_t parameter_count, Creator creator) {
    if (name.empty()) {
        throw std::invalid_argument("Figure name cannot be empty");
    }

    if (!creator) {
        throw std::invalid_argument("Figure creator cannot be empty");
    }

    const auto [it, inserted] = descriptors.emplace(name, Descriptor{parameter_count, std::move(creator)});

    if (!inserted) {
        throw std::invalid_argument("Figure type is already registered: " + name);
    }
}

const FigureCatalog::Descriptor* FigureCatalog::find(const std::string& name) const {
    const auto it = descriptors.find(name);
    if (it == descriptors.end()) {
        return nullptr;
    }

    return &it->second;
}

const std::map<std::string, FigureCatalog::Descriptor>& FigureCatalog::entries() const {
    return descriptors;
}

bool FigureCatalog::empty() const {
    return descriptors.empty();
}

std::size_t FigureCatalog::size() const {
    return descriptors.size();
}
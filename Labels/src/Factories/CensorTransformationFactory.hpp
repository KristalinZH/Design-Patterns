#ifndef CENSOR_TRANSFORMATION_FACTORY_HPP
#define CENSOR_TRANSFORMATION_FACTORY_HPP

#include "Transformations/CensorTransformation.hpp"
#include <unordered_map>
#include <cstddef>
#include <memory>
#include <string>

class CensorTransformationFactory {
public:
    static constexpr std::size_t MAX_FLYWEIGHT_LENGTH = 4;

    std::shared_ptr<const CensorTransformation> create(const std::string& word);
    std::size_t getCachedCount() const;

private:
    std::unordered_map<std::string, std::shared_ptr<const CensorTransformation>> cache;
};

#endif
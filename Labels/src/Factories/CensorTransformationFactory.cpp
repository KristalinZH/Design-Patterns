#include "CensorTransformationFactory.hpp"

std::shared_ptr<const CensorTransformation> CensorTransformationFactory::create(const std::string& word) {
    if (word.size() > MAX_FLYWEIGHT_LENGTH) {
        return std::make_shared<const CensorTransformation>(word);
    }

    auto it = cache.find(word);
    if (it != cache.end()) {
        return it->second;
    }

    auto transformation = std::make_shared<const CensorTransformation>(word);
    cache.emplace(word, transformation);
    return transformation;
}

std::size_t CensorTransformationFactory::getCachedCount() const {
    return cache.size();
}
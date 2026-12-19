#ifndef STREAM_FIGURE_FACTORY
#define STREAM_FIGURE_FACTORY

#include <istream>
#include "FigureFactory.hpp"
#include "StringFigureFactory.hpp"

class StreamFigureFactory : public FigureFactory {
    public:
        explicit StreamFigureFactory(const FigureCatalog& _catalog, std::istream& _input);

        StreamFigureFactory(const StreamFigureFactory&) = delete;
        StreamFigureFactory& operator=(const StreamFigureFactory&) = delete;

        StreamFigureFactory(StreamFigureFactory&&) = delete;
        StreamFigureFactory& operator=(StreamFigureFactory&&) = delete;

        ~StreamFigureFactory() override = default;
        
        std::unique_ptr<Figure> create() override;
    private:
        std::istream& input;
        StringFigureFactory stringFactory;
};

#endif
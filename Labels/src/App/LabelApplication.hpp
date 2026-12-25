#ifndef LABEL_APPLICATION_HPP
#define LABEL_APPLICATION_HPP

#include "Labels/Label.hpp"
#include "InteractiveLabelBuilder.hpp"
#include "Factories/CensorTransformationFactory.hpp"
#include <optional>
#include <cstddef>
#include <istream>
#include <ostream>
#include <memory>
#include <vector>

class LabelApplication {
public:
    LabelApplication(
        InteractiveLabelBuilder& builder,
        std::shared_ptr<const CensorTransformationFactory> censorFactory,
        std::istream& in,
        std::ostream& out
    );

    void run();

private:
    std::optional<std::size_t> selectLabelIndex();
    void handleCreateLabel();
    void handlePrintLabel();
    void handleAddDecorator();
    void handleRemoveDecorator();
    void handleShowCacheCount() const;

    InteractiveLabelBuilder& builder;
    std::shared_ptr<const CensorTransformationFactory> censorFactory;
    std::istream& in;
    std::ostream& out;
    std::vector<std::unique_ptr<Label>> labels;
};

#endif
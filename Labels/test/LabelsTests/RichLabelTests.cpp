#include "Labels/Label.hpp"
#include "Labels/RichLabel.hpp"
#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include <memory>

TEST_CASE("RichLabel stores text and formatting metadata", "[RichLabel]") {
    RichLabel label("Title", "#1A2B3C", "Roboto", 16);

    REQUIRE(label.getText() == "Title");
    REQUIRE(label.getColor() == "#1A2B3C");
    REQUIRE(label.getFontName() == "Roboto");
    REQUIRE(label.getFontSize() == 16);
}

TEST_CASE("RichLabel allows empty text", "[RichLabel]") {
    RichLabel label("", "black", "Arial", 12);
    REQUIRE(label.getText().empty());
}

TEST_CASE("RichLabel works polymorphically through Label interface", "[RichLabel]") {
    std::unique_ptr<Label> label = std::make_unique<RichLabel>("Heading", "blue", "Verdana", 20);
    REQUIRE(label->getText() == "Heading");
}

TEST_CASE("RichLabel rejects invalid formatting arguments", "[RichLabel]") {
    SECTION("Empty color") {
        REQUIRE_THROWS_AS(RichLabel("text", "", "Arial", 12), std::invalid_argument);
    }

    SECTION("Empty font name") {
        REQUIRE_THROWS_AS(RichLabel("text", "red", "", 12), std::invalid_argument);
    }

    SECTION("Zero font size") {
        REQUIRE_THROWS_AS(RichLabel("text", "red", "Arial", 0), std::invalid_argument);
    }

    SECTION("Negative font size") {
        REQUIRE_THROWS_AS(RichLabel("text", "red", "Arial", -10), std::invalid_argument);
    }
}
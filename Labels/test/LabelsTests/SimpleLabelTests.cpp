#include "Labels/Label.hpp"
#include "Labels/SimpleLabel.hpp"
#include <catch2/catch_test_macros.hpp>
#include <memory>


TEST_CASE("SimpleLabel returns its stored text", "[SimpleLabel]") {
    SimpleLabel label("some text");
    REQUIRE(label.getText() == "some text");
}

TEST_CASE("SimpleLabel handles empty and whitespace-only text", "[SimpleLabel]") {
    SECTION("Empty string") {
        SimpleLabel label("");
        REQUIRE(label.getText().empty());
    }

    SECTION("Whitespace preserved as-is") {
        SimpleLabel label("  leading and trailing  ");
        REQUIRE(label.getText() == "  leading and trailing  ");
    }
}

TEST_CASE("SimpleLabel works polymorphically through Label interface", "[SimpleLabel]") {
    std::unique_ptr<Label> label = std::make_unique<SimpleLabel>("polymorphic");
    REQUIRE(label->getText() == "polymorphic");
}
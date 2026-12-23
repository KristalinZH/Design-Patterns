#include "Transformations/NormalizeSpaceTransformation.hpp"
#include "Transformations/DecorateTransformation.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("NormalizeSpaceTransformation collapses consecutive spaces into a single space", "[NormalizeSpaceTransformation]") {
    NormalizeSpaceTransformation transform;

    SECTION("Spec example") {
        REQUIRE(transform.transform("some   text") == "some text");
    }

    SECTION("Multiple groups of spaces including leading and trailing") {
        REQUIRE(transform.transform("   some    more   text  ") == " some more text ");
    }

    SECTION("Only spaces") {
        REQUIRE(transform.transform("     ") == " ");
    }

    SECTION("Already normalized or empty") {
        REQUIRE(transform.transform("some text") == "some text");
        REQUIRE(transform.transform("").empty());
    }
}

TEST_CASE("NormalizeSpaceTransformation equality", "[NormalizeSpaceTransformation]") {
    NormalizeSpaceTransformation t1;
    NormalizeSpaceTransformation t2;
    DecorateTransformation other;

    REQUIRE(t1.equals(t2));
    REQUIRE_FALSE(t1.equals(other));
}
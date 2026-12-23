#include "Transformations/RightTrimTransformation.hpp"
#include "Transformations/LeftTrimTransformation.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("LeftTrimTransformation removes leading whitespace only", "[LeftTrimTransformation]") {
    LeftTrimTransformation transform;

    SECTION("Spec example") {
        REQUIRE(transform.transform(" some text") == "some text");
    }

    SECTION("Multiple spaces, tabs, and newlines") {
        REQUIRE(transform.transform("  \t\n\r  some text  ") == "some text  ");
    }

    SECTION("No leading whitespace") {
        REQUIRE(transform.transform("some text ") == "some text ");
    }

    SECTION("Empty and whitespace-only strings") {
        REQUIRE(transform.transform("").empty());
        REQUIRE(transform.transform("   \t\n ").empty());
    }
}

TEST_CASE("LeftTrimTransformation equality", "[LeftTrimTransformation]") {
    LeftTrimTransformation t1;
    LeftTrimTransformation t2;
    RightTrimTransformation other;

    REQUIRE(t1.equals(t2));
    REQUIRE_FALSE(t1.equals(other));
}
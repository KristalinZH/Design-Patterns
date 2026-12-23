#include "Transformations/RightTrimTransformation.hpp"
#include "Transformations/LeftTrimTransformation.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("RightTrimTransformation removes trailing whitespace only", "[RightTrimTransformation]") {
    RightTrimTransformation transform;

    SECTION("Spec example") {
        REQUIRE(transform.transform("some text ") == "some text");
    }

    SECTION("Multiple trailing spaces, tabs, and newlines") {
        REQUIRE(transform.transform("  some text  \t\n\r ") == "  some text");
    }

    SECTION("No trailing whitespace") {
        REQUIRE(transform.transform(" some text") == " some text");
    }

    SECTION("Empty and whitespace-only strings") {
        REQUIRE(transform.transform("").empty());
        REQUIRE(transform.transform("  \t\n  ").empty());
    }
}

TEST_CASE("RightTrimTransformation equality", "[RightTrimTransformation]") {
    RightTrimTransformation t1;
    RightTrimTransformation t2;
    LeftTrimTransformation other;

    REQUIRE(t1.equals(t2));
    REQUIRE_FALSE(t1.equals(other));
}
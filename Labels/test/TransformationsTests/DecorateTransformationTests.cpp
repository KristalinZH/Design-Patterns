#include "Transformations/CapitalizeTransformation.hpp"
#include "Transformations/DecorateTransformation.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("DecorateTransformation wraps text with decorative brackets", "[DecorateTransformation]") {
    DecorateTransformation transform;

    SECTION("Spec example") {
        REQUIRE(transform.transform("abc") == "-={ abc }=-");
    }

    SECTION("Multi-word text") {
        REQUIRE(transform.transform("Abc def") == "-={ Abc def }=-");
    }

    SECTION("Empty string") {
        REQUIRE(transform.transform("") == "-={  }=-");
    }
}

TEST_CASE("DecorateTransformation equality", "[DecorateTransformation]") {
    DecorateTransformation t1;
    DecorateTransformation t2;
    CapitalizeTransformation other;

    REQUIRE(t1.equals(t2));
    REQUIRE_FALSE(t1.equals(other));
}
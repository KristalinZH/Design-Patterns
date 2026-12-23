#include "Transformations/ReplaceTransformation.hpp"
#include "Transformations/CensorTransformation.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("CensorTransformation replaces all occurrences of target word with asterisks", "[CensorTransformation]") {
    SECTION("Spec example") {
        CensorTransformation censor("abc");
        REQUIRE(censor.getWord() == "abc");
        REQUIRE(censor.transform(" abc def abcdef") == " *** def ***def");
    }

    SECTION("Case-sensitive matching") {
        CensorTransformation censor("abc");
        REQUIRE(censor.transform("ABC Abc abc") == "ABC Abc ***");
    }

    SECTION("Overlapping pattern replaced left-to-right") {
        CensorTransformation censor("aa");
        REQUIRE(censor.transform("aaa") == "**a");
    }

    SECTION("Target not found or empty inputs") {
        CensorTransformation censor("xyz");
        REQUIRE(censor.transform("abc def") == "abc def");
        REQUIRE(censor.transform("").empty());

        CensorTransformation emptyCensor("");
        REQUIRE(emptyCensor.transform("abc") == "abc");
    }
}

TEST_CASE("CensorTransformation equality compares type and word", "[CensorTransformation]") {
    CensorTransformation c1("abc");
    CensorTransformation c2("abc");
    CensorTransformation c3("xyz");
    ReplaceTransformation replace("abc", "***");

    REQUIRE(c1.equals(c2));
    REQUIRE_FALSE(c1.equals(c3));
    REQUIRE_FALSE(c1.equals(replace));
}
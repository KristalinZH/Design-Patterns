#include "Transformations/ReplaceTransformation.hpp"
#include "Transformations/CensorTransformation.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("ReplaceTransformation replaces all case-sensitive occurrences", "[ReplaceTransformation]") {
    SECTION("Spec example") {
        ReplaceTransformation replace("abc", "d");
        REQUIRE(replace.getFrom() == "abc");
        REQUIRE(replace.getTo() == "d");
        REQUIRE(replace.transform(" abc abcdef") == " d ddef");
    }

    SECTION("Case-sensitive matching") {
        ReplaceTransformation replace("abc", "X");
        REQUIRE(replace.transform("Abc ABC abc") == "Abc ABC X");
    }

    SECTION("Replacement containing target does not loop infinitely") {
        ReplaceTransformation replace("a", "aa");
        REQUIRE(replace.transform("aba") == "aabaa");
    }

    SECTION("Replacement with empty string removes occurrences") {
        ReplaceTransformation replace("abc", "");
        REQUIRE(replace.transform("xabcyabcz") == "xyz");
    }

    SECTION("Empty target or empty text leaves text unchanged") {
        ReplaceTransformation emptyFrom("", "x");
        REQUIRE(emptyFrom.transform("abc") == "abc");

        ReplaceTransformation normal("abc", "d");
        REQUIRE(normal.transform("").empty());
    }
}

TEST_CASE("ReplaceTransformation equality compares type, from, and to", "[ReplaceTransformation]") {
    ReplaceTransformation r1("abc", "def");
    ReplaceTransformation r2("abc", "def");
    ReplaceTransformation r3("abc", "xyz");
    ReplaceTransformation r4("xyz", "def");
    CensorTransformation censor("abc");

    REQUIRE(r1.equals(r2));
    REQUIRE_FALSE(r1.equals(r3));
    REQUIRE_FALSE(r1.equals(r4));
    REQUIRE_FALSE(r1.equals(censor));
}
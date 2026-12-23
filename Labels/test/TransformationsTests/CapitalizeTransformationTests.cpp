#include "Transformations/CapitalizeTransformation.hpp"
#include "Transformations/DecorateTransformation.hpp"
#include "Transformations/TextTransformation.hpp"
#include <catch2/catch_test_macros.hpp>
#include <memory>

TEST_CASE("CapitalizeTransformation capitalizes first character if it is a letter", "[CapitalizeTransformation]") {
    CapitalizeTransformation transform;

    SECTION("Spec example") {
        REQUIRE(transform.transform("some text") == "Some text");
    }

    SECTION("Single lowercase letter") {
        REQUIRE(transform.transform("a") == "A");
    }

    SECTION("Already capitalized") {
        REQUIRE(transform.transform("Some text") == "Some text");
    }
}

TEST_CASE("CapitalizeTransformation leaves text unchanged when first character is not a letter", "[CapitalizeTransformation]") {
    CapitalizeTransformation transform;

    SECTION("Empty string") {
        REQUIRE(transform.transform("").empty());
    }

    SECTION("Leading space") {
        REQUIRE(transform.transform(" some text") == " some text");
    }

    SECTION("Leading digit or punctuation") {
        REQUIRE(transform.transform("123abc") == "123abc");
        REQUIRE(transform.transform("-abc") == "-abc");
    }
}

TEST_CASE("CapitalizeTransformation equality and polymorphism", "[CapitalizeTransformation]") {
    std::shared_ptr<const TextTransformation> t1 = std::make_shared<CapitalizeTransformation>();
    std::shared_ptr<const TextTransformation> t2 = std::make_shared<CapitalizeTransformation>();
    std::shared_ptr<const TextTransformation> other = std::make_shared<DecorateTransformation>();

    REQUIRE(t1->transform("hello") == "Hello");
    REQUIRE(t1->equals(*t2));
    REQUIRE_FALSE(t1->equals(*other));
}
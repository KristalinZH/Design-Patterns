#include "RandomGenerators/Mt19937RandomGenerator.hpp"
#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include <cstddef>

TEST_CASE("Mt19937RandomGenerator produces indices within bounds", "[Mt19937RandomGenerator]") {
    Mt19937RandomGenerator rng(42);

    for (int i = 0; i < 100; ++i) {
        const std::size_t idx = rng.nextIndex(5);
        REQUIRE(idx < 5);
    }
}

TEST_CASE("Mt19937RandomGenerator with bound 1 always returns 0", "[Mt19937RandomGenerator]") {
    Mt19937RandomGenerator rng(123);

    for (int i = 0; i < 20; ++i) {
        REQUIRE(rng.nextIndex(1) == 0);
    }
}

TEST_CASE("Mt19937RandomGenerator with same seed produces identical sequences", "[Mt19937RandomGenerator]") {
    Mt19937RandomGenerator rng1(999);
    Mt19937RandomGenerator rng2(999);

    for (int i = 0; i < 25; ++i) {
        REQUIRE(rng1.nextIndex(100) == rng2.nextIndex(100));
    }
}

TEST_CASE("Mt19937RandomGenerator throws on zero bound", "[Mt19937RandomGenerator]") {
    Mt19937RandomGenerator rng(7);
    REQUIRE_THROWS_AS(rng.nextIndex(0), std::invalid_argument);
}
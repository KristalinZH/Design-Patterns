#include <cmath>
#include <limits>
#include <vector>
#include <cstddef>
#include <stdexcept>

#include "Mt19937RandomGenerator.hpp"
#include "catch2/catch_all.hpp"

TEST_CASE("Mt19937RandomGenerator next_index respects bounds", "[Mt19937RandomGenerator]") {
    Mt19937RandomGenerator generator(42u);

    SECTION("Always returns 0 when max_inclusive is 0") {
        for (int i = 0; i < 100; ++i) {
            REQUIRE(generator.next_index(0) == 0);
        }
    }

    SECTION("Generates indices within [0, max_inclusive] and hits both endpoints") {
        constexpr std::size_t max_inclusive = 4;
        std::vector<std::size_t> counts(max_inclusive + 1, 0);

        constexpr std::size_t sample_size = 5000;
        for (std::size_t i = 0; i < sample_size; ++i) {
            const std::size_t index = generator.next_index(max_inclusive);
            REQUIRE(index <= max_inclusive);
            ++counts[index];
        }

        // Chi-squared test for uniform distribution over 5 buckets:
        // df = 4, critical value at alpha = 0.001 is 18.467.
        const double expected = static_cast<double>(sample_size) / static_cast<double>(counts.size());
        double chi_squared = 0.0;

        for (const std::size_t observed : counts) {
            REQUIRE(observed > 0);
            const double diff = static_cast<double>(observed) - expected;
            chi_squared += (diff * diff) / expected;
        }

        REQUIRE(chi_squared < 18.467);
    }
}

TEST_CASE("Mt19937RandomGenerator next_double respects bounds", "[Mt19937RandomGenerator]") {
    Mt19937RandomGenerator generator(42u);

    SECTION("Returns exact value when min equals max") {
        REQUIRE(generator.next_double(5.5, 5.5) == Catch::Approx(5.5));
        REQUIRE(generator.next_double(0.0, 0.0) == Catch::Approx(0.0));
        REQUIRE(generator.next_double(-3.25, -3.25) == Catch::Approx(-3.25));
    }

    SECTION("Generates values within positive range") {
        constexpr double min_val = 2.5;
        constexpr double max_val = 7.5;

        for (int i = 0; i < 1000; ++i) {
            const double value = generator.next_double(min_val, max_val);
            REQUIRE(std::isfinite(value));
            REQUIRE(value >= min_val);
            REQUIRE(value <= max_val);
        }
    }

    SECTION("Generates values within negative and mixed ranges") {
        constexpr double min_val = -10.0;
        constexpr double max_val = 10.0;

        bool saw_negative = false;
        bool saw_positive = false;

        for (int i = 0; i < 1000; ++i) {
            const double value = generator.next_double(min_val, max_val);
            REQUIRE(std::isfinite(value));
            REQUIRE(value >= min_val);
            REQUIRE(value <= max_val);

            if (value < 0.0) {
                saw_negative = true;
            }
            if (value > 0.0) {
                saw_positive = true;
            }
        }

        REQUIRE(saw_negative);
        REQUIRE(saw_positive);
    }
}

TEST_CASE("Mt19937RandomGenerator validates next_double bounds", "[Mt19937RandomGenerator]") {
    Mt19937RandomGenerator generator(42u);

    const double inf = std::numeric_limits<double>::infinity();
    const double neg_inf = -std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();

    SECTION("Rejects min greater than max") {
        REQUIRE_THROWS_AS(generator.next_double(10.0, 5.0), std::invalid_argument);
    }

    SECTION("Rejects infinite bounds") {
        REQUIRE_THROWS_AS(generator.next_double(1.0, inf), std::invalid_argument);
        REQUIRE_THROWS_AS(generator.next_double(neg_inf, 1.0), std::invalid_argument);
        REQUIRE_THROWS_AS(generator.next_double(neg_inf, inf), std::invalid_argument);
    }

    SECTION("Rejects NaN bounds") {
        REQUIRE_THROWS_AS(generator.next_double(nan, 10.0), std::invalid_argument);
        REQUIRE_THROWS_AS(generator.next_double(1.0, nan), std::invalid_argument);
        REQUIRE_THROWS_AS(generator.next_double(nan, nan), std::invalid_argument);
    }
}

TEST_CASE("Mt19937RandomGenerator is reproducible with the same seed", "[Mt19937RandomGenerator]") {
    Mt19937RandomGenerator first(12345u);
    Mt19937RandomGenerator second(12345u);

    for (int i = 0; i < 100; ++i) {
        REQUIRE(first.next_index(100) == second.next_index(100));
        REQUIRE(first.next_double(1.0, 100.0) == second.next_double(1.0, 100.0));
    }
}
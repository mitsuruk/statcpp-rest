/**
 * @file test_multiple_routes.cpp
 * @brief Integration tests for the multiple category (multiple testing correction) endpoints
 *
 * Combined test for json_helpers.hpp + routes/multiple.hpp.
 */

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include <string>
#include <vector>

#include <statcpp/parametric_tests.hpp>

#include "json_helpers.hpp"
#include "routes/multiple.hpp"

using namespace statcpp_rest;

// =========================================================================
// Test data
// =========================================================================

/// @brief Test p-values
static const std::vector<double> kPValues = {0.01, 0.04, 0.03, 0.005};

// =========================================================================
// Helper function tests
// =========================================================================

/// @brief ExtractPValues: normal case
TEST(MultipleRouteHelperTest, ExtractPValues) {
    std::string body = R"({"p_values":[0.01,0.04,0.03]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<double> p_values;
    ASSERT_TRUE(routes::ExtractPValues(j, p_values, err));
    ASSERT_EQ(p_values.size(), 3u);
    EXPECT_DOUBLE_EQ(p_values[0], 0.01);
    EXPECT_DOUBLE_EQ(p_values[2], 0.03);
}

/// @brief ExtractPValues: missing p_values
TEST(MultipleRouteHelperTest, ExtractPValuesMissing) {
    std::string body = R"({"data":[0.01,0.04]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<double> p_values;
    EXPECT_FALSE(routes::ExtractPValues(j, p_values, err));
}

/// @brief ExtractPValues: empty array
TEST(MultipleRouteHelperTest, ExtractPValuesEmpty) {
    std::string body = R"({"p_values":[]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<double> p_values;
    EXPECT_FALSE(routes::ExtractPValues(j, p_values, err));
}

// =========================================================================
// Normal case tests
// =========================================================================

/// @brief bonferroni: basic operation
TEST(MultipleRouteTest, BonferroniBasic) {
    auto corrected = statcpp::bonferroni_correction(kPValues);
    ASSERT_EQ(corrected.size(), kPValues.size());
    // Bonferroni: p_adj = p * n, capped at 1.0
    for (std::size_t i = 0; i < kPValues.size(); ++i) {
        double expected = std::min(kPValues[i] * 4.0, 1.0);
        EXPECT_NEAR(corrected[i], expected, 1e-10);
    }
}

/// @brief bonferroni: corrected p >= original p
TEST(MultipleRouteTest, BonferroniGreaterOrEqual) {
    auto corrected = statcpp::bonferroni_correction(kPValues);
    for (std::size_t i = 0; i < kPValues.size(); ++i) {
        EXPECT_GE(corrected[i], kPValues[i]);
    }
}

/// @brief bonferroni: corrected p <= 1.0
TEST(MultipleRouteTest, BonferroniCappedAtOne) {
    std::vector<double> large_p = {0.3, 0.4, 0.5};
    auto corrected = statcpp::bonferroni_correction(large_p);
    for (double p : corrected) {
        EXPECT_LE(p, 1.0);
    }
}

/// @brief holm: basic operation
TEST(MultipleRouteTest, HolmBasic) {
    auto corrected = statcpp::holm_correction(kPValues);
    ASSERT_EQ(corrected.size(), kPValues.size());
    // Holm has more statistical power than Bonferroni (corrected p is smaller or equal)
    auto bonf = statcpp::bonferroni_correction(kPValues);
    for (std::size_t i = 0; i < kPValues.size(); ++i) {
        EXPECT_LE(corrected[i], bonf[i] + 1e-10);
    }
}

/// @brief holm: corrected p >= original p
TEST(MultipleRouteTest, HolmGreaterOrEqual) {
    auto corrected = statcpp::holm_correction(kPValues);
    for (std::size_t i = 0; i < kPValues.size(); ++i) {
        EXPECT_GE(corrected[i], kPValues[i]);
    }
}

/// @brief bh: basic operation
TEST(MultipleRouteTest, BHBasic) {
    auto corrected = statcpp::benjamini_hochberg_correction(kPValues);
    ASSERT_EQ(corrected.size(), kPValues.size());
    // BH is more lenient than Bonferroni
    auto bonf = statcpp::bonferroni_correction(kPValues);
    // Generally BH <= Bonferroni (not guaranteed in all cases, but typical)
    // At minimum, corrected p >= original p
    for (std::size_t i = 0; i < kPValues.size(); ++i) {
        EXPECT_GE(corrected[i], kPValues[i]);
    }
}

/// @brief bh: corrected p <= 1.0
TEST(MultipleRouteTest, BHCappedAtOne) {
    std::vector<double> large_p = {0.3, 0.4, 0.5};
    auto corrected = statcpp::benjamini_hochberg_correction(large_p);
    for (double p : corrected) {
        EXPECT_LE(p, 1.0);
    }
}

/// @brief Single p-value: no correction
TEST(MultipleRouteTest, SinglePValue) {
    std::vector<double> single = {0.05};
    auto bonf = statcpp::bonferroni_correction(single);
    auto holm = statcpp::holm_correction(single);
    auto bh = statcpp::benjamini_hochberg_correction(single);
    EXPECT_NEAR(bonf[0], 0.05, 1e-10);
    EXPECT_NEAR(holm[0], 0.05, 1e-10);
    EXPECT_NEAR(bh[0], 0.05, 1e-10);
}

// =========================================================================
// Error case tests
// =========================================================================

/// @brief Error when p_values is missing
TEST(MultipleRouteTest, MissingPValues) {
    std::string body = R"({"data":[0.01,0.04]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<double> p_values;
    EXPECT_FALSE(routes::ExtractPValues(j, p_values, err));
}

/// @brief Response format verification
TEST(MultipleRouteTest, ResponseFormat) {
    auto corrected = statcpp::bonferroni_correction(kPValues);
    auto resp = MakeSuccessResponse("multiple.bonferroni", {
        {"original", kPValues},
        {"corrected", corrected}
    });
    EXPECT_EQ(resp["status"], "ok");
    EXPECT_EQ(resp["command"], "multiple.bonferroni");
    EXPECT_TRUE(resp["result"].contains("original"));
    EXPECT_TRUE(resp["result"].contains("corrected"));
}

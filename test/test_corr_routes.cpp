/**
 * @file test_corr_routes.cpp
 * @brief Integration tests for the corr category (correlation and covariance) endpoints
 *
 * Combined test for json_helpers.hpp + routes/corr.hpp.
 */

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include <cmath>
#include <string>
#include <vector>

#include <statcpp/correlation_covariance.hpp>

#include "json_helpers.hpp"

using namespace statcpp_rest;

// =========================================================================
// Test data
// =========================================================================

/// @brief Perfect positive correlation data
static const std::vector<double> kX = {1, 2, 3, 4, 5};
static const std::vector<double> kY = {2, 4, 6, 8, 10};

/// @brief Data with non-linear relationship
static const std::vector<double> kA = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
static const std::vector<double> kB = {10, 8, 6, 5, 4, 3, 3, 2, 1, 1};

// =========================================================================
// Normal case tests
// =========================================================================

/// @brief pearson: perfect positive correlation
TEST(CorrRouteTest, PearsonPerfect) {
    double val = statcpp::pearson_correlation(kX.begin(), kX.end(), kY.begin(), kY.end());
    EXPECT_DOUBLE_EQ(val, 1.0);
}

/// @brief pearson: negative correlation
TEST(CorrRouteTest, PearsonNegative) {
    double val = statcpp::pearson_correlation(kA.begin(), kA.end(), kB.begin(), kB.end());
    EXPECT_LT(val, 0.0);
    EXPECT_GT(val, -1.0);
}

/// @brief spearman: perfect positive correlation
TEST(CorrRouteTest, SpearmanPerfect) {
    double val = statcpp::spearman_correlation(kX.begin(), kX.end(), kY.begin(), kY.end());
    EXPECT_DOUBLE_EQ(val, 1.0);
}

/// @brief spearman: negative correlation
TEST(CorrRouteTest, SpearmanNegative) {
    double val = statcpp::spearman_correlation(kA.begin(), kA.end(), kB.begin(), kB.end());
    EXPECT_LT(val, 0.0);
}

/// @brief kendall: perfect positive correlation
TEST(CorrRouteTest, KendallPerfect) {
    double val = statcpp::kendall_tau(kX.begin(), kX.end(), kY.begin(), kY.end());
    EXPECT_DOUBLE_EQ(val, 1.0);
}

/// @brief kendall: negative correlation
TEST(CorrRouteTest, KendallNegative) {
    double val = statcpp::kendall_tau(kA.begin(), kA.end(), kB.begin(), kB.end());
    EXPECT_LT(val, 0.0);
}

/// @brief sample_covariance: kX, kY
TEST(CorrRouteTest, CovSample) {
    double val = statcpp::sample_covariance(kX.begin(), kX.end(), kY.begin(), kY.end());
    EXPECT_DOUBLE_EQ(val, 5.0);
}

/// @brief population_covariance: kX, kY
TEST(CorrRouteTest, CovPopulation) {
    double val = statcpp::population_covariance(kX.begin(), kX.end(), kY.begin(), kY.end());
    EXPECT_DOUBLE_EQ(val, 4.0);
}

// =========================================================================
// Error case tests
// =========================================================================

/// @brief Error when data1/data2 is missing
TEST(CorrRouteTest, MissingTwoSampleData) {
    std::string body = R"({"data":[1,2,3]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<double> d1, d2;
    EXPECT_FALSE(ExtractTwoSampleData(j, d1, d2, err));
}

/// @brief Parsing population flag
TEST(CorrRouteTest, PopulationFlag) {
    std::string body = R"({"data1":[1,2,3],"data2":[4,5,6],"options":{"population":true}})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    auto opts = ExtractOptions(j);
    EXPECT_TRUE(opts.value("population", false));
}

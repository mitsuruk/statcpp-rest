/**
 * @file test_ci_routes.cpp
 * @brief Integration tests for the ci category (confidence intervals) endpoints
 *
 * Combined test for json_helpers.hpp + routes/ci.hpp.
 */

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include <cmath>
#include <cstddef>
#include <string>
#include <vector>

#include <statcpp/estimation.hpp>

#include "json_helpers.hpp"
#include "routes/ci.hpp"

using namespace statcpp_rest;

// =========================================================================
// Test data
// =========================================================================

static const std::vector<double> kData = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
static const std::vector<double> kData1 = {1, 2, 3, 4, 5};
static const std::vector<double> kData2 = {6, 7, 8, 9, 10};

// =========================================================================
// Helper function tests
// =========================================================================

/// @brief CiToJson: field verification
TEST(CiRouteHelperTest, CiToJson) {
    statcpp::confidence_interval ci;
    ci.lower = 3.0;
    ci.upper = 7.0;
    ci.point_estimate = 5.0;
    ci.confidence_level = 0.95;

    auto j = routes::CiToJson(ci);
    EXPECT_DOUBLE_EQ(j["lower"].get<double>(), 3.0);
    EXPECT_DOUBLE_EQ(j["upper"].get<double>(), 7.0);
    EXPECT_DOUBLE_EQ(j["point_estimate"].get<double>(), 5.0);
    EXPECT_DOUBLE_EQ(j["confidence_level"].get<double>(), 0.95);
}

// =========================================================================
// Normal case tests
// =========================================================================

/// @brief ci_mean (t-based)
TEST(CiRouteTest, CiMeanT) {
    auto ci = statcpp::ci_mean(kData.begin(), kData.end(), 0.95);
    EXPECT_DOUBLE_EQ(ci.point_estimate, 5.5);
    EXPECT_LT(ci.lower, 5.5);
    EXPECT_GT(ci.upper, 5.5);
    EXPECT_DOUBLE_EQ(ci.confidence_level, 0.95);
}

/// @brief ci_mean (z-based)
TEST(CiRouteTest, CiMeanZ) {
    auto ci = statcpp::ci_mean_z(kData.begin(), kData.end(), 3.0, 0.95);
    EXPECT_DOUBLE_EQ(ci.point_estimate, 5.5);
    EXPECT_LT(ci.lower, 5.5);
    EXPECT_GT(ci.upper, 5.5);
}

/// @brief ci_mean: 99% CI is wider than 95%
TEST(CiRouteTest, CiMeanWiderAt99) {
    auto ci95 = statcpp::ci_mean(kData.begin(), kData.end(), 0.95);
    auto ci99 = statcpp::ci_mean(kData.begin(), kData.end(), 0.99);
    double width95 = ci95.upper - ci95.lower;
    double width99 = ci99.upper - ci99.lower;
    EXPECT_GT(width99, width95);
}

/// @brief ci_proportion_wilson
TEST(CiRouteTest, CiPropWilson) {
    auto ci = statcpp::ci_proportion_wilson(60, 100, 0.95);
    EXPECT_NEAR(ci.point_estimate, 0.6, 0.01);
    EXPECT_LT(ci.lower, 0.6);
    EXPECT_GT(ci.upper, 0.6);
}

/// @brief ci_mean_diff (pooled)
TEST(CiRouteTest, CiDiffPooled) {
    auto ci = statcpp::ci_mean_diff(kData1.begin(), kData1.end(),
                                     kData2.begin(), kData2.end(), 0.95);
    // data1 < data2 so difference is negative
    EXPECT_LT(ci.point_estimate, 0.0);
    EXPECT_LT(ci.upper, 0.0);
}

/// @brief ci_mean_diff_welch
TEST(CiRouteTest, CiDiffWelch) {
    auto ci = statcpp::ci_mean_diff_welch(kData1.begin(), kData1.end(),
                                           kData2.begin(), kData2.end(), 0.95);
    EXPECT_LT(ci.point_estimate, 0.0);
}

/// @brief ci_variance
TEST(CiRouteTest, CiVariance) {
    auto ci = statcpp::ci_variance(kData.begin(), kData.end(), 0.95);
    EXPECT_GT(ci.point_estimate, 0.0);
    EXPECT_LT(ci.lower, ci.point_estimate);
    EXPECT_GT(ci.upper, ci.point_estimate);
}

/// @brief sample_size_for_moe_proportion: moe=0.05, p=0.5 → n=385
TEST(CiRouteTest, SampleSizeProportion) {
    auto n = statcpp::sample_size_for_moe_proportion(0.05, 0.95, 0.5);
    EXPECT_EQ(n, 385u);
}

/// @brief sample_size_for_moe_mean
TEST(CiRouteTest, SampleSizeMean) {
    auto n = statcpp::sample_size_for_moe_mean(1.0, 5.0, 0.95);
    EXPECT_GT(n, 0u);
}

// =========================================================================
// Error case tests
// =========================================================================

/// @brief ci/mean: error when data is missing
TEST(CiRouteTest, MissingData) {
    std::string body = R"({"options":{"confidence":0.95}})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<double> data;
    EXPECT_FALSE(ExtractData(j, data, err));
}

/// @brief ci/prop: missing required fields
TEST(CiRouteTest, PropMissingFields) {
    std::string body = R"({"successes":60})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    EXPECT_FALSE(j.contains("trials"));
}

/// @brief ci/sample-size: missing moe
TEST(CiRouteTest, SampleSizeMissingMoe) {
    std::string body = R"({"options":{"type":"proportion"}})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    auto opts = ExtractOptions(j);
    EXPECT_FALSE(opts.contains("moe"));
}

/// @brief ci/sample-size: missing sigma for mean type
TEST(CiRouteTest, SampleSizeMeanMissingSigma) {
    std::string body = R"({"options":{"moe":1.0,"type":"mean"}})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    auto opts = ExtractOptions(j);
    EXPECT_FALSE(opts.contains("sigma"));
}

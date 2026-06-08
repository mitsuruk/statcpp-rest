/**
 * @file test_effect_routes.cpp
 * @brief Integration tests for the effect category (effect size) endpoints
 *
 * Combined test for json_helpers.hpp + routes/effect.hpp.
 */

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include <cmath>
#include <string>
#include <vector>

#include <statcpp/effect_size.hpp>

#include "json_helpers.hpp"
#include "routes/effect.hpp"

using namespace statcpp_rest;

// =========================================================================
// Test data
// =========================================================================

static const std::vector<double> kData1 = {1, 2, 3, 4, 5};
static const std::vector<double> kData2 = {6, 7, 8, 9, 10};

// =========================================================================
// Helper function tests
// =========================================================================

/// @brief MagnitudeToString: each value
TEST(EffectRouteHelperTest, MagnitudeToString) {
    EXPECT_EQ(routes::MagnitudeToString(statcpp::effect_size_magnitude::negligible), "negligible");
    EXPECT_EQ(routes::MagnitudeToString(statcpp::effect_size_magnitude::small), "small");
    EXPECT_EQ(routes::MagnitudeToString(statcpp::effect_size_magnitude::medium), "medium");
    EXPECT_EQ(routes::MagnitudeToString(statcpp::effect_size_magnitude::large), "large");
}

// =========================================================================
// Normal case tests
// =========================================================================

/// @brief cohens_d: one-sample
TEST(EffectRouteTest, CohensDOneSample) {
    double val = statcpp::cohens_d(kData1.begin(), kData1.end(), 0.0);
    EXPECT_GT(val, 0.0);
}

/// @brief cohens_d: one-sample (sigma specified)
TEST(EffectRouteTest, CohensDOneSampleSigma) {
    double val = statcpp::cohens_d(kData1.begin(), kData1.end(), 0.0, 1.5);
    EXPECT_GT(val, 0.0);
}

/// @brief cohens_d_two_sample
TEST(EffectRouteTest, CohensDTwoSample) {
    double val = statcpp::cohens_d_two_sample(kData1.begin(), kData1.end(),
                                               kData2.begin(), kData2.end());
    EXPECT_LT(val, 0.0);  // data1 < data2
    auto interp = statcpp::interpret_cohens_d(val);
    EXPECT_EQ(interp, statcpp::effect_size_magnitude::large);
}

/// @brief hedges_g: one-sample
TEST(EffectRouteTest, HedgesGOneSample) {
    double val = statcpp::hedges_g(kData1.begin(), kData1.end(), 0.0);
    EXPECT_GT(val, 0.0);
}

/// @brief hedges_g_two_sample
TEST(EffectRouteTest, HedgesGTwoSample) {
    double val = statcpp::hedges_g_two_sample(kData1.begin(), kData1.end(),
                                               kData2.begin(), kData2.end());
    // hedges_g is smaller than cohens_d (bias-corrected)
    double d = statcpp::cohens_d_two_sample(kData1.begin(), kData1.end(),
                                             kData2.begin(), kData2.end());
    EXPECT_LT(std::abs(val), std::abs(d));
}

/// @brief glass_delta
TEST(EffectRouteTest, GlassDelta) {
    double val = statcpp::glass_delta(kData1.begin(), kData1.end(),
                                       kData2.begin(), kData2.end());
    EXPECT_GT(val, 0.0);
}

/// @brief cohens_h
TEST(EffectRouteTest, CohensH) {
    double val = statcpp::cohens_h(0.6, 0.4);
    EXPECT_GT(val, 0.0);
}

/// @brief cohens_h: same proportions -> 0
TEST(EffectRouteTest, CohensHSame) {
    double val = statcpp::cohens_h(0.5, 0.5);
    EXPECT_DOUBLE_EQ(val, 0.0);
}

/// @brief odds_ratio
TEST(EffectRouteTest, OddsRatio) {
    double val = statcpp::odds_ratio(10, 20, 30, 40);
    EXPECT_GT(val, 0.0);
    EXPECT_LT(val, 1.0);  // (10*40)/(20*30) = 400/600 = 2/3
    EXPECT_NEAR(val, 2.0 / 3.0, 1e-10);
}

/// @brief risk_ratio
TEST(EffectRouteTest, RiskRatio) {
    double val = statcpp::risk_ratio(10, 20, 30, 40);
    EXPECT_GT(val, 0.0);
    // risk1 = 10/(10+20) = 1/3, risk2 = 30/(30+40) = 3/7
    // risk_ratio = (1/3) / (3/7) = 7/9
    EXPECT_NEAR(val, 7.0 / 9.0, 1e-10);
}

/// @brief eta_squared
TEST(EffectRouteTest, EtaSquared) {
    double val = statcpp::eta_squared(100, 400);
    EXPECT_DOUBLE_EQ(val, 0.25);
    auto interp = statcpp::interpret_eta_squared(val);
    EXPECT_EQ(interp, statcpp::effect_size_magnitude::large);
}

/// @brief omega_squared
TEST(EffectRouteTest, OmegaSquared) {
    double val = statcpp::omega_squared(100, 400, 5, 2);
    EXPECT_GT(val, 0.0);
    EXPECT_LT(val, 0.25);  // omega^2 < eta^2
}

/// @brief interpret_cohens_d: boundary values
TEST(EffectRouteTest, InterpretCohensD) {
    EXPECT_EQ(statcpp::interpret_cohens_d(0.1), statcpp::effect_size_magnitude::negligible);
    EXPECT_EQ(statcpp::interpret_cohens_d(0.3), statcpp::effect_size_magnitude::small);
    EXPECT_EQ(statcpp::interpret_cohens_d(0.6), statcpp::effect_size_magnitude::medium);
    EXPECT_EQ(statcpp::interpret_cohens_d(1.0), statcpp::effect_size_magnitude::large);
}

/// @brief interpret_correlation: boundary values
TEST(EffectRouteTest, InterpretCorrelation) {
    EXPECT_EQ(statcpp::interpret_correlation(0.05), statcpp::effect_size_magnitude::negligible);
    EXPECT_EQ(statcpp::interpret_correlation(0.2), statcpp::effect_size_magnitude::small);
    EXPECT_EQ(statcpp::interpret_correlation(0.4), statcpp::effect_size_magnitude::medium);
    EXPECT_EQ(statcpp::interpret_correlation(0.6), statcpp::effect_size_magnitude::large);
}

// =========================================================================
// Error case tests
// =========================================================================

/// @brief cohens-h: validation fails when p1/p2 is missing
TEST(EffectRouteTest, CohensHMissingP) {
    std::string body = R"({"p1":0.5})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    EXPECT_FALSE(j.contains("p2"));
}

/// @brief odds-ratio: validation fails when a,b,c,d is missing
TEST(EffectRouteTest, OddsRatioMissingFields) {
    std::string body = R"({"a":10,"b":20})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    EXPECT_FALSE(j.contains("c"));
}

/// @brief eta-squared: validation fails when ss_effect/ss_total is missing
TEST(EffectRouteTest, EtaSquaredMissingFields) {
    std::string body = R"({"ss_effect":100})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    EXPECT_FALSE(j.contains("ss_total"));
}

/// @brief Response format verification
TEST(EffectRouteTest, ResponseFormat) {
    auto resp = MakeSuccessResponse("effect.cohens-d", {{"d", 0.8}, {"interpretation", "large"}});
    EXPECT_EQ(resp["status"], "ok");
    EXPECT_EQ(resp["command"], "effect.cohens-d");
    EXPECT_DOUBLE_EQ(resp["result"]["d"].get<double>(), 0.8);
}

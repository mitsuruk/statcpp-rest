/**
 * @file test_reg_routes.cpp
 * @brief Integration tests for the reg category (regression analysis) endpoints
 *
 * Combined test for json_helpers.hpp + routes/reg.hpp.
 */

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include <cmath>
#include <string>
#include <vector>

#include <statcpp/linear_regression.hpp>

#include "json_helpers.hpp"
#include "routes/reg.hpp"

using namespace statcpp_rest;

// =========================================================================
// Test data
// =========================================================================

/// @brief Simple regression (perfect linear: y = 2x + 1)
static const std::vector<double> kX = {1, 2, 3, 4, 5};
static const std::vector<double> kY = {3, 5, 7, 9, 11};

/// @brief Simple regression (with noise)
static const std::vector<double> kXn = {1, 2, 3, 4, 5};
static const std::vector<double> kYn = {2, 4, 5, 4, 5};

/// @brief Multiple regression (5 observations x 2 predictors)
static const std::vector<std::vector<double>> kXm = {
    {1, 5}, {2, 3}, {3, 4}, {4, 2}, {5, 1}
};
static const std::vector<double> kYm = {10, 8, 9, 6, 4};

// =========================================================================
// Helper function tests
// =========================================================================

/// @brief SimpleResultToJson: field verification
TEST(RegRouteHelperTest, SimpleResultToJson) {
    auto result = statcpp::simple_linear_regression(
        kX.begin(), kX.end(), kY.begin(), kY.end());
    auto j = routes::SimpleResultToJson(result);
    EXPECT_TRUE(j.contains("intercept"));
    EXPECT_TRUE(j.contains("slope"));
    EXPECT_TRUE(j.contains("r_squared"));
    EXPECT_TRUE(j.contains("f_statistic"));
    EXPECT_TRUE(j.contains("ss_total"));
}

/// @brief MultipleResultToJson: field verification
TEST(RegRouteHelperTest, MultipleResultToJson) {
    auto result = statcpp::multiple_linear_regression(kXm, kYm);
    auto j = routes::MultipleResultToJson(result);
    EXPECT_TRUE(j.contains("coefficients"));
    EXPECT_TRUE(j.contains("coefficient_se"));
    EXPECT_TRUE(j.contains("t_statistics"));
    EXPECT_TRUE(j.contains("p_values"));
    EXPECT_TRUE(j.contains("r_squared"));
}

/// @brief DiagnosticsToJson: field verification
TEST(RegRouteHelperTest, DiagnosticsToJson) {
    auto model = statcpp::simple_linear_regression(
        kXn.begin(), kXn.end(), kYn.begin(), kYn.end());
    auto diag = statcpp::compute_residual_diagnostics(
        model, kXn.begin(), kXn.end(), kYn.begin(), kYn.end());
    auto j = routes::DiagnosticsToJson(diag);
    EXPECT_TRUE(j.contains("residuals"));
    EXPECT_TRUE(j.contains("standardized_residuals"));
    EXPECT_TRUE(j.contains("studentized_residuals"));
    EXPECT_TRUE(j.contains("hat_values"));
    EXPECT_TRUE(j.contains("cooks_distance"));
    EXPECT_TRUE(j.contains("durbin_watson"));
}

/// @brief ExtractMatrixX: normal case
TEST(RegRouteHelperTest, ExtractMatrixX) {
    std::string body = R"({"X":[[1,2],[3,4],[5,6]]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<std::vector<double>> X;
    ASSERT_TRUE(routes::ExtractMatrixX(j, X, err));
    ASSERT_EQ(X.size(), 3u);
    EXPECT_EQ(X[0].size(), 2u);
    EXPECT_DOUBLE_EQ(X[0][0], 1.0);
    EXPECT_DOUBLE_EQ(X[2][1], 6.0);
}

/// @brief ExtractY: normal case
TEST(RegRouteHelperTest, ExtractY) {
    std::string body = R"({"y":[10,20,30]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<double> y;
    ASSERT_TRUE(routes::ExtractY(j, y, err));
    ASSERT_EQ(y.size(), 3u);
    EXPECT_DOUBLE_EQ(y[0], 10.0);
}

// =========================================================================
// Normal case tests
// =========================================================================

/// @brief Simple regression: perfect linear (y = 2x + 1)
TEST(RegRouteTest, SimpleRegressionPerfect) {
    auto result = statcpp::simple_linear_regression(
        kX.begin(), kX.end(), kY.begin(), kY.end());
    EXPECT_NEAR(result.intercept, 1.0, 1e-10);
    EXPECT_NEAR(result.slope, 2.0, 1e-10);
    EXPECT_NEAR(result.r_squared, 1.0, 1e-10);
}

/// @brief Simple regression: with noise
TEST(RegRouteTest, SimpleRegressionNoisy) {
    auto result = statcpp::simple_linear_regression(
        kXn.begin(), kXn.end(), kYn.begin(), kYn.end());
    EXPECT_DOUBLE_EQ(result.r_squared, 0.6);
    EXPECT_GT(result.slope, 0.0);
}

/// @brief Multiple regression: basic operation
TEST(RegRouteTest, MultipleRegression) {
    auto result = statcpp::multiple_linear_regression(kXm, kYm);
    EXPECT_GT(result.r_squared, 0.9);
    EXPECT_EQ(result.coefficients.size(), 3u);  // intercept + 2 predictors
    EXPECT_NEAR(result.df_regression, 2.0, 1e-10);
}

/// @brief predict: simple regression
TEST(RegRouteTest, PredictSimple) {
    auto model = statcpp::simple_linear_regression(
        kX.begin(), kX.end(), kY.begin(), kY.end());
    double pred = statcpp::predict(model, 6.0);
    EXPECT_NEAR(pred, 13.0, 1e-10);  // 2*6 + 1
}

/// @brief predict: multiple regression
TEST(RegRouteTest, PredictMultiple) {
    auto model = statcpp::multiple_linear_regression(kXm, kYm);
    double pred = statcpp::predict(model, {3.0, 3.0});
    EXPECT_GT(pred, 0.0);
}

/// @brief prediction_interval_simple: basic operation
TEST(RegRouteTest, PredictionInterval) {
    auto model = statcpp::simple_linear_regression(
        kXn.begin(), kXn.end(), kYn.begin(), kYn.end());
    auto pi = statcpp::prediction_interval_simple(
        model, kXn.begin(), kXn.end(), 3.0, 0.95);
    EXPECT_LT(pi.lower, pi.prediction);
    EXPECT_GT(pi.upper, pi.prediction);
    EXPECT_GT(pi.se_prediction, 0.0);
}

/// @brief confidence_interval_mean: narrower than prediction interval
TEST(RegRouteTest, ConfidenceIntervalMean) {
    auto model = statcpp::simple_linear_regression(
        kXn.begin(), kXn.end(), kYn.begin(), kYn.end());
    auto pi = statcpp::prediction_interval_simple(
        model, kXn.begin(), kXn.end(), 3.0, 0.95);
    auto ci = statcpp::confidence_interval_mean(
        model, kXn.begin(), kXn.end(), 3.0, 0.95);
    double pi_width = pi.upper - pi.lower;
    double ci_width = ci.upper - ci.lower;
    EXPECT_LT(ci_width, pi_width);
}

/// @brief residual_diagnostics: simple regression
TEST(RegRouteTest, ResidualDiagnosticsSimple) {
    auto model = statcpp::simple_linear_regression(
        kXn.begin(), kXn.end(), kYn.begin(), kYn.end());
    auto diag = statcpp::compute_residual_diagnostics(
        model, kXn.begin(), kXn.end(), kYn.begin(), kYn.end());
    EXPECT_EQ(diag.residuals.size(), 5u);
    EXPECT_EQ(diag.cooks_distance.size(), 5u);
    EXPECT_GT(diag.durbin_watson, 0.0);
    EXPECT_LT(diag.durbin_watson, 4.0);
}

/// @brief residual_diagnostics: multiple regression
TEST(RegRouteTest, ResidualDiagnosticsMultiple) {
    auto model = statcpp::multiple_linear_regression(kXm, kYm);
    auto diag = statcpp::compute_residual_diagnostics(model, kXm, kYm);
    EXPECT_EQ(diag.residuals.size(), 5u);
    EXPECT_GT(diag.durbin_watson, 0.0);
}

/// @brief compute_vif: basic operation
TEST(RegRouteTest, VIF) {
    auto vif = statcpp::compute_vif(kXm);
    EXPECT_EQ(vif.size(), 2u);
    for (double v : vif) {
        EXPECT_GT(v, 1.0);  // VIF >= 1
    }
}

// =========================================================================
// Error case tests
// =========================================================================

/// @brief reg/simple: error when data is missing
TEST(RegRouteTest, MissingData) {
    std::string body = R"({"data1":[1,2,3]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<double> d1, d2;
    EXPECT_FALSE(ExtractTwoSampleData(j, d1, d2, err));
}

/// @brief reg/multiple: error when X is missing
TEST(RegRouteTest, MissingX) {
    std::string body = R"({"y":[1,2,3]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<std::vector<double>> X;
    EXPECT_FALSE(routes::ExtractMatrixX(j, X, err));
}

/// @brief reg/multiple: error when y is missing
TEST(RegRouteTest, MissingY) {
    std::string body = R"({"X":[[1,2],[3,4]]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<double> y;
    EXPECT_FALSE(routes::ExtractY(j, y, err));
}

/// @brief ExtractMatrixX: empty X
TEST(RegRouteTest, EmptyX) {
    std::string body = R"({"X":[]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<std::vector<double>> X;
    EXPECT_FALSE(routes::ExtractMatrixX(j, X, err));
}

/// @brief ExtractY: empty y
TEST(RegRouteTest, EmptyY) {
    std::string body = R"({"y":[]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<double> y;
    EXPECT_FALSE(routes::ExtractY(j, y, err));
}

/// @brief Response format verification
TEST(RegRouteTest, ResponseFormat) {
    auto resp = MakeSuccessResponse("reg.simple", {{"r_squared", 0.95}});
    EXPECT_EQ(resp["status"], "ok");
    EXPECT_EQ(resp["command"], "reg.simple");
    EXPECT_DOUBLE_EQ(resp["result"]["r_squared"].get<double>(), 0.95);
}

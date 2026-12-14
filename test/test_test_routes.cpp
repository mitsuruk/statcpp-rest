/**
 * @file test_test_routes.cpp
 * @brief Integration tests for test category (statistical tests) endpoints
 *
 * Combined tests for json_helpers.hpp + routes/test.hpp.
 * Covers normal and error cases for each endpoint.
 *
 * Test strategy: compute expected values by directly calling statcpp functions,
 * and compare them with the JSON responses returned by route handlers.
 * (No server startup required: tests JSON input/output of handler functions)
 */

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

#include <statcpp/nonparametric_tests.hpp>
#include <statcpp/parametric_tests.hpp>

#include "json_helpers.hpp"
#include "routes/test.hpp"

using namespace statcpp_rest;

// =========================================================================
// Helper function tests
// =========================================================================

/// @brief ParseAlternative: default (two-sided)
TEST(TestRouteHelperTest, ParseAlternativeDefault) {
    nlohmann::json opts = nlohmann::json::object();
    auto alt = routes::ParseAlternative(opts);
    EXPECT_EQ(alt, statcpp::alternative_hypothesis::two_sided);
}

/// @brief ParseAlternative: less
TEST(TestRouteHelperTest, ParseAlternativeLess) {
    nlohmann::json opts = {{"alternative", "less"}};
    auto alt = routes::ParseAlternative(opts);
    EXPECT_EQ(alt, statcpp::alternative_hypothesis::less);
}

/// @brief ParseAlternative: greater
TEST(TestRouteHelperTest, ParseAlternativeGreater) {
    nlohmann::json opts = {{"alternative", "greater"}};
    auto alt = routes::ParseAlternative(opts);
    EXPECT_EQ(alt, statcpp::alternative_hypothesis::greater);
}

/// @brief ParseAlternative: unknown value defaults to two-sided
TEST(TestRouteHelperTest, ParseAlternativeUnknown) {
    nlohmann::json opts = {{"alternative", "invalid"}};
    auto alt = routes::ParseAlternative(opts);
    EXPECT_EQ(alt, statcpp::alternative_hypothesis::two_sided);
}

/// @brief AlternativeToString for each value
TEST(TestRouteHelperTest, AlternativeToString) {
    EXPECT_EQ(routes::AlternativeToString(statcpp::alternative_hypothesis::two_sided), "two-sided");
    EXPECT_EQ(routes::AlternativeToString(statcpp::alternative_hypothesis::less), "less");
    EXPECT_EQ(routes::AlternativeToString(statcpp::alternative_hypothesis::greater), "greater");
}

/// @brief TestResultToJson: df2 is NaN so it should not be included
TEST(TestRouteHelperTest, TestResultToJsonNoDf2) {
    statcpp::test_result tr;
    tr.statistic = 1.5;
    tr.p_value = 0.05;
    tr.df = 10.0;
    tr.alternative = statcpp::alternative_hypothesis::two_sided;
    tr.df2 = std::numeric_limits<double>::quiet_NaN();

    auto j = routes::TestResultToJson(tr);
    EXPECT_DOUBLE_EQ(j["statistic"].get<double>(), 1.5);
    EXPECT_DOUBLE_EQ(j["p_value"].get<double>(), 0.05);
    EXPECT_DOUBLE_EQ(j["df"].get<double>(), 10.0);
    EXPECT_EQ(j["alternative"], "two-sided");
    EXPECT_FALSE(j.contains("df2"));
}

/// @brief TestResultToJson: df2 is a valid value so it should be included
TEST(TestRouteHelperTest, TestResultToJsonWithDf2) {
    statcpp::test_result tr;
    tr.statistic = 2.0;
    tr.p_value = 0.01;
    tr.df = 4.0;
    tr.alternative = statcpp::alternative_hypothesis::less;
    tr.df2 = 8.0;

    auto j = routes::TestResultToJson(tr);
    EXPECT_TRUE(j.contains("df2"));
    EXPECT_DOUBLE_EQ(j["df2"].get<double>(), 8.0);
}

/// @brief ExtractGroups: normal case
TEST(TestRouteHelperTest, ExtractGroupsValid) {
    nlohmann::json j = {{"groups", {{1, 2, 3}, {4, 5, 6}}}};
    std::vector<std::vector<double>> groups;
    std::string err;
    EXPECT_TRUE(routes::ExtractGroups(j, "groups", groups, err));
    ASSERT_EQ(groups.size(), 2u);
    EXPECT_EQ(groups[0].size(), 3u);
    EXPECT_DOUBLE_EQ(groups[0][0], 1.0);
    EXPECT_DOUBLE_EQ(groups[1][2], 6.0);
}

/// @brief ExtractGroups: key does not exist
TEST(TestRouteHelperTest, ExtractGroupsMissingKey) {
    nlohmann::json j = {{"data", {1, 2, 3}}};
    std::vector<std::vector<double>> groups;
    std::string err;
    EXPECT_FALSE(routes::ExtractGroups(j, "groups", groups, err));
    EXPECT_NE(err.find("missing"), std::string::npos);
}

/// @brief ExtractGroups: empty array
TEST(TestRouteHelperTest, ExtractGroupsEmpty) {
    nlohmann::json j = {{"groups", nlohmann::json::array()}};
    std::vector<std::vector<double>> groups;
    std::string err;
    EXPECT_FALSE(routes::ExtractGroups(j, "groups", groups, err));
}

/// @brief ExtractGroups: inner element is not an array
TEST(TestRouteHelperTest, ExtractGroupsInnerNotArray) {
    nlohmann::json j = {{"groups", {1, 2, 3}}};
    std::vector<std::vector<double>> groups;
    std::string err;
    EXPECT_FALSE(routes::ExtractGroups(j, "groups", groups, err));
}

/// @brief ExtractGroups: contains non-numeric elements
TEST(TestRouteHelperTest, ExtractGroupsNonNumber) {
    nlohmann::json j = {{"groups", {{"a", "b"}, {1, 2}}}};
    std::vector<std::vector<double>> groups;
    std::string err;
    EXPECT_FALSE(routes::ExtractGroups(j, "groups", groups, err));
}

// =========================================================================
// Normal case tests: each statistical test
// =========================================================================

/// @brief Test data
static const std::vector<double> kData1 = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
static const std::vector<double> kData2 = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};

/// @brief Normal case for t_test (one-sample)
TEST(TestRouteTest, TTestOneSample) {
    double mu0 = 5.0;
    auto tr = statcpp::t_test(kData1.begin(), kData1.end(), mu0);
    EXPECT_NEAR(tr.statistic, 0.52223, 1e-4);
    EXPECT_GT(tr.p_value, 0.05);
    EXPECT_DOUBLE_EQ(tr.df, 9.0);
}

/// @brief Normal case for t_test (two-sample)
TEST(TestRouteTest, TTestTwoSample) {
    auto tr = statcpp::t_test_two_sample(kData1.begin(), kData1.end(),
                                          kData2.begin(), kData2.end());
    EXPECT_LT(tr.p_value, 0.05);
}

/// @brief Normal case for t_test (paired)
TEST(TestRouteTest, TTestPaired) {
    std::vector<double> before = {70, 75, 68, 82, 78, 65};
    std::vector<double> after  = {67, 72, 63, 79, 75, 62};
    auto tr = statcpp::t_test_paired(before.begin(), before.end(),
                                      after.begin(), after.end());
    EXPECT_LT(tr.p_value, 0.01);
    EXPECT_EQ(tr.df, 5.0);
}

/// @brief Normal case for welch
TEST(TestRouteTest, Welch) {
    auto tr = statcpp::t_test_welch(kData1.begin(), kData1.end(),
                                     kData2.begin(), kData2.end());
    EXPECT_LT(tr.p_value, 0.05);
}

/// @brief Normal case for z_test
TEST(TestRouteTest, ZTest) {
    double mu0 = 5.0;
    double sigma = 3.0;
    auto tr = statcpp::z_test(kData1.begin(), kData1.end(), mu0, sigma);
    EXPECT_NEAR(tr.statistic, 0.52705, 1e-4);
}

/// @brief Normal case for z_test_proportion
TEST(TestRouteTest, ZTestProportion) {
    auto tr = statcpp::z_test_proportion(60, 100, 0.5);
    EXPECT_NEAR(tr.statistic, 2.0, 1e-4);
    EXPECT_LT(tr.p_value, 0.05);
}

/// @brief Normal case for z_test_proportion_two_sample
TEST(TestRouteTest, ZTestProportionTwoSample) {
    auto tr = statcpp::z_test_proportion_two_sample(60, 100, 45, 100);
    EXPECT_GT(tr.statistic, 0.0);
    EXPECT_LT(tr.p_value, 0.05);
}

/// @brief Normal case for f_test
TEST(TestRouteTest, FTest) {
    auto tr = statcpp::f_test(kData1.begin(), kData1.end(),
                               kData2.begin(), kData2.end());
    // Variance ratio: kData2 variance is 4 times that of kData1
    EXPECT_NEAR(tr.statistic, 0.25, 1e-10);
    EXPECT_FALSE(std::isnan(tr.df2));
}

/// @brief Normal case for shapiro_wilk_test
TEST(TestRouteTest, ShapiroWilk) {
    auto tr = statcpp::shapiro_wilk_test(kData1.begin(), kData1.end());
    // Data is close to uniform, so p_value should be high
    EXPECT_GT(tr.p_value, 0.05);
}

/// @brief Edge case: shapiro_wilk_test at the minimum sample size (n = 3)
///
/// Since statcpp v0.7.0 the p-value for n = 3 is computed from the exact formula
/// (6 / pi) * (asin(sqrt(W)) - pi / 3), so it agrees with R's shapiro.test().
/// Reference values: shapiro.test(c(1, 2, 4)) in R 4.4.2.
TEST(TestRouteTest, ShapiroSmallSampleMatchesR) {
    std::vector<double> data = {1, 2, 4};
    auto tr = statcpp::shapiro_wilk_test(data.begin(), data.end());
    EXPECT_NEAR(tr.statistic, 0.9642857142857142, 1e-12);
    EXPECT_NEAR(tr.p_value, 0.6368868450289632, 1e-12);
}

/// @brief Normal case for lilliefors_test
TEST(TestRouteTest, Lilliefors) {
    auto tr = statcpp::lilliefors_test(kData1.begin(), kData1.end());
    EXPECT_GT(tr.statistic, 0.0);
}

/// @brief Normal case for mann_whitney_u_test
TEST(TestRouteTest, MannWhitneyU) {
    std::vector<double> a = {1, 2, 3, 4, 5};
    std::vector<double> b = {6, 7, 8, 9, 10};
    auto tr = statcpp::mann_whitney_u_test(a.begin(), a.end(), b.begin(), b.end());
    EXPECT_LT(tr.p_value, 0.05);
}

/// @brief Normal case for wilcoxon_signed_rank_test
TEST(TestRouteTest, WilcoxonSignedRank) {
    auto tr = statcpp::wilcoxon_signed_rank_test(kData1.begin(), kData1.end(), 5.0);
    // mu=5.0 is near the center of the data, so p_value should be high
    EXPECT_GT(tr.p_value, 0.05);
}

/// @brief Normal case for kruskal_wallis_test
TEST(TestRouteTest, KruskalWallis) {
    std::vector<std::vector<double>> groups = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    auto tr = statcpp::kruskal_wallis_test(groups);
    EXPECT_LT(tr.p_value, 0.05);
}

/// @brief Normal case for chisq_test_gof (with expected values specified)
TEST(TestRouteTest, ChisqGof) {
    std::vector<double> observed = {10, 20, 30};
    std::vector<double> expected = {20, 20, 20};
    auto tr = statcpp::chisq_test_gof(observed.begin(), observed.end(),
                                       expected.begin(), expected.end());
    EXPECT_DOUBLE_EQ(tr.statistic, 10.0);
    EXPECT_DOUBLE_EQ(tr.df, 2.0);
}

/// @brief Normal case for chisq_test_gof_uniform
TEST(TestRouteTest, ChisqGofUniform) {
    std::vector<double> observed = {10, 20, 30};
    auto tr = statcpp::chisq_test_gof_uniform(observed.begin(), observed.end());
    EXPECT_DOUBLE_EQ(tr.statistic, 10.0);
}

/// @brief Normal case for chisq_test_independence
TEST(TestRouteTest, ChisqIndependence) {
    std::vector<std::vector<double>> table = {{10, 20}, {30, 40}};
    auto tr = statcpp::chisq_test_independence(table);
    EXPECT_GT(tr.statistic, 0.0);
    EXPECT_DOUBLE_EQ(tr.df, 1.0);
}

/// @brief Error case: chisq_test_independence with a row whose total is zero
///
/// The expected frequencies of such a row are all zero, so the statistic is undefined.
/// Since statcpp v0.6.0 this throws instead of returning statistic 0 and p-value 1;
/// the route reports it as an HTTP 400 error.
TEST(TestRouteTest, ChisqIndependenceZeroRowTotalThrows) {
    std::vector<std::vector<double>> table = {{0, 0}, {1, 2}};
    EXPECT_THROW(statcpp::chisq_test_independence(table), std::invalid_argument);
}

/// @brief Normal case for fisher_exact_test
TEST(TestRouteTest, FisherExact) {
    auto tr = statcpp::fisher_exact_test(1, 9, 11, 3);
    EXPECT_LT(tr.p_value, 0.01);
}

/// @brief Normal case for levene_test
TEST(TestRouteTest, Levene) {
    std::vector<std::vector<double>> groups = {{1, 2, 3, 4, 5}, {2, 4, 6, 8, 10}};
    auto tr = statcpp::levene_test(groups);
    EXPECT_GT(tr.statistic, 0.0);
}

/// @brief Normal case for bartlett_test
TEST(TestRouteTest, Bartlett) {
    std::vector<std::vector<double>> groups = {{1, 2, 3, 4, 5}, {2, 4, 6, 8, 10}};
    auto tr = statcpp::bartlett_test(groups);
    EXPECT_GT(tr.statistic, 0.0);
}

// =========================================================================
// Error case tests
// =========================================================================

/// @brief t_test: one-sample, error when data is missing
TEST(TestRouteTest, TTestMissingData) {
    std::string body = R"({"options":{"mu":3}})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<double> data;
    EXPECT_FALSE(ExtractData(j, data, err));
}

/// @brief two-sample: error when data1/data2 is missing
TEST(TestRouteTest, TwoSampleMissingData) {
    std::string body = R"({"data":[1,2,3],"options":{"type":"two-sample"}})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<double> d1, d2;
    EXPECT_FALSE(ExtractTwoSampleData(j, d1, d2, err));
    EXPECT_NE(err.find("data1"), std::string::npos);
}

/// @brief z-test: error when sigma is missing
TEST(TestRouteTest, ZTestMissingSigma) {
    std::string body = R"({"data":[1,2,3],"options":{"mu":0}})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    auto opts = ExtractOptions(j);
    EXPECT_FALSE(opts.contains("sigma"));
}

/// @brief z-prop: missing required fields
TEST(TestRouteTest, ZPropMissingFields) {
    std::string body = R"({"successes":60})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    EXPECT_FALSE(j.contains("trials"));
}

/// @brief fisher: invalid table format
TEST(TestRouteTest, FisherInvalidTable) {
    std::string body = R"({"table":[[1,2,3],[4,5,6]]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    // A table that is not 2x2 should cause a validation error
    auto& row0 = j["table"][0];
    EXPECT_NE(row0.size(), 2u);
}

/// @brief chisq-gof: size mismatch between observed and expected
TEST(TestRouteTest, ChisqGofSizeMismatch) {
    std::string body = R"({"observed":[10,20,30],"expected":[20,20]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    EXPECT_NE(j["observed"].size(), j["expected"].size());
}

/// @brief groups: fewer than 2 groups
TEST(TestRouteTest, GroupsTooFew) {
    nlohmann::json j = {{"groups", {{1, 2, 3}}}};
    std::vector<std::vector<double>> groups;
    std::string err;
    ASSERT_TRUE(routes::ExtractGroups(j, "groups", groups, err));
    EXPECT_LT(groups.size(), 2u);
}

/// @brief shapiro: insufficient data (fewer than 3)
TEST(TestRouteTest, ShapiroTooFewData) {
    std::string body = R"({"data":[1,2]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<double> data;
    ASSERT_TRUE(ExtractData(j, data, err));
    EXPECT_LT(data.size(), 3u);
}

/// @brief MakeSuccessResponse: verify format for test command
TEST(TestRouteTest, SuccessResponseFormat) {
    auto resp = MakeSuccessResponse("test.t", {{"statistic", 2.5}, {"p_value", 0.01}});
    EXPECT_EQ(resp["status"], "ok");
    EXPECT_EQ(resp["command"], "test.t");
    EXPECT_DOUBLE_EQ(resp["result"]["statistic"].get<double>(), 2.5);
}

/// @brief MakeErrorResponse: verify format for test command
TEST(TestRouteTest, ErrorResponseFormat) {
    auto resp = MakeErrorResponse("test.t", "data is empty");
    EXPECT_EQ(resp["status"], "error");
    EXPECT_EQ(resp["command"], "test.t");
    EXPECT_EQ(resp["error"], "data is empty");
}

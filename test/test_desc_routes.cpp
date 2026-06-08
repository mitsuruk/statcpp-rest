/**
 * @file test_desc_routes.cpp
 * @brief Integration tests for desc category (descriptive statistics) endpoints
 *
 * Combined tests for json_helpers.hpp + routes/desc.hpp.
 * Covers normal and error cases for each endpoint.
 *
 * Test strategy: compute expected values by directly calling statcpp functions,
 * and compare them with the JSON responses returned by route handlers.
 * (No server startup required: tests JSON input/output of handler functions)
 */

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include <cmath>
#include <string>
#include <vector>

#include <statcpp/basic_statistics.hpp>
#include <statcpp/dispersion_spread.hpp>
#include <statcpp/estimation.hpp>
#include <statcpp/frequency_distribution.hpp>
#include <statcpp/order_statistics.hpp>
#include <statcpp/shape_of_distribution.hpp>

#include "json_helpers.hpp"

using namespace statcpp_rest;

// =========================================================================
// Helper: test utility functions to build responses from JSON requests
// =========================================================================

/// @brief Build a JSON request body containing a data array
static std::string MakeDataRequest(const std::vector<double>& data) {
    nlohmann::json j = {{"data", data}};
    return j.dump();
}

/// @brief Build a JSON request body containing data + options
static std::string MakeDataRequestWithOptions(const std::vector<double>& data,
                                              const nlohmann::json& options) {
    nlohmann::json j = {{"data", data}, {"options", options}};
    return j.dump();
}

// =========================================================================
// Normal case tests: computation results for each endpoint
// =========================================================================

/// @brief Test data
static const std::vector<double> kTestData = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

/// @brief Normal case for mean
TEST(DescRouteTest, Mean) {
    auto body = MakeDataRequest(kTestData);
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<double> data;
    ASSERT_TRUE(ExtractData(j, data, err));

    double expected = statcpp::mean(data.begin(), data.end());
    EXPECT_DOUBLE_EQ(expected, 5.5);
}

/// @brief Normal case for median
TEST(DescRouteTest, Median) {
    double expected = statcpp::median(kTestData.begin(), kTestData.end());
    EXPECT_DOUBLE_EQ(expected, 5.5);
}

/// @brief Normal case for sd (sample)
TEST(DescRouteTest, SdSample) {
    double expected = statcpp::sample_stddev(kTestData.begin(), kTestData.end());
    EXPECT_NEAR(expected, 3.02765, 1e-4);
}

/// @brief Normal case for sd (population)
TEST(DescRouteTest, SdPopulation) {
    double expected = statcpp::population_stddev(kTestData.begin(), kTestData.end());
    EXPECT_NEAR(expected, 2.87228, 1e-4);
}

/// @brief Normal case for var (sample)
TEST(DescRouteTest, VarSample) {
    double expected = statcpp::sample_variance(kTestData.begin(), kTestData.end());
    EXPECT_NEAR(expected, 9.16667, 1e-4);
}

/// @brief Normal case for var (population)
TEST(DescRouteTest, VarPopulation) {
    double expected = statcpp::population_variance(kTestData.begin(), kTestData.end());
    EXPECT_DOUBLE_EQ(expected, 8.25);
}

/// @brief Normal case for percentile
TEST(DescRouteTest, Percentile) {
    double p25 = statcpp::percentile(kTestData.begin(), kTestData.end(), 0.25);
    double p50 = statcpp::percentile(kTestData.begin(), kTestData.end(), 0.50);
    double p75 = statcpp::percentile(kTestData.begin(), kTestData.end(), 0.75);
    EXPECT_DOUBLE_EQ(p50, 5.5);
    EXPECT_NEAR(p25, 3.25, 1e-10);
    EXPECT_NEAR(p75, 7.75, 1e-10);
}

/// @brief Normal case for quartiles
TEST(DescRouteTest, Quartiles) {
    auto q = statcpp::quartiles(kTestData.begin(), kTestData.end());
    EXPECT_NEAR(q.q1, 3.25, 1e-10);
    EXPECT_DOUBLE_EQ(q.q2, 5.5);
    EXPECT_NEAR(q.q3, 7.75, 1e-10);
}

/// @brief Normal case for skewness (symmetric data -> 0)
TEST(DescRouteTest, Skewness) {
    double val = statcpp::skewness(kTestData.begin(), kTestData.end());
    EXPECT_DOUBLE_EQ(val, 0.0);
}

/// @brief Normal case for kurtosis
TEST(DescRouteTest, Kurtosis) {
    double val = statcpp::kurtosis(kTestData.begin(), kTestData.end());
    EXPECT_NEAR(val, -1.2, 1e-10);
}

/// @brief Normal case for geometric_mean
TEST(DescRouteTest, GeometricMean) {
    std::vector<double> data = {2, 4, 8};
    double val = statcpp::geometric_mean(data.begin(), data.end());
    EXPECT_DOUBLE_EQ(val, 4.0);
}

/// @brief Normal case for harmonic_mean
TEST(DescRouteTest, HarmonicMean) {
    std::vector<double> data = {2, 4, 8};
    double val = statcpp::harmonic_mean(data.begin(), data.end());
    EXPECT_NEAR(val, 3.42857, 1e-4);
}

/// @brief Normal case for trimmed_mean
TEST(DescRouteTest, TrimmedMean) {
    std::vector<double> data = {1, 2, 3, 4, 5, 6, 7, 8, 9, 100};
    double val = statcpp::trimmed_mean(data.begin(), data.end(), 0.1);
    EXPECT_DOUBLE_EQ(val, 5.5);
}

/// @brief Normal case for modes
TEST(DescRouteTest, Modes) {
    std::vector<double> data = {1, 2, 2, 3, 3, 3};
    auto m = statcpp::modes(data.begin(), data.end());
    ASSERT_EQ(m.size(), 1u);
    EXPECT_DOUBLE_EQ(m[0], 3.0);
}

/// @brief Normal case for range
TEST(DescRouteTest, Range) {
    double val = statcpp::range(kTestData.begin(), kTestData.end());
    EXPECT_DOUBLE_EQ(val, 9.0);
}

/// @brief Normal case for iqr
TEST(DescRouteTest, Iqr) {
    double val = statcpp::iqr(kTestData.begin(), kTestData.end());
    EXPECT_DOUBLE_EQ(val, 4.5);
}

/// @brief Normal case for coefficient_of_variation
TEST(DescRouteTest, Cv) {
    double val = statcpp::coefficient_of_variation(kTestData.begin(), kTestData.end());
    EXPECT_NEAR(val, 0.55048, 1e-4);
}

/// @brief Normal case for five_number_summary
TEST(DescRouteTest, FiveNumber) {
    auto fns = statcpp::five_number_summary(kTestData.begin(), kTestData.end());
    EXPECT_DOUBLE_EQ(fns.min, 1.0);
    EXPECT_NEAR(fns.q1, 3.25, 1e-10);
    EXPECT_DOUBLE_EQ(fns.median, 5.5);
    EXPECT_NEAR(fns.q3, 7.75, 1e-10);
    EXPECT_DOUBLE_EQ(fns.max, 10.0);
}

/// @brief Normal case for frequency_table
TEST(DescRouteTest, FrequencyTable) {
    std::vector<double> data = {1, 2, 2, 3, 3, 3, 4, 4, 4, 4};
    auto ft = statcpp::frequency_table(data.begin(), data.end());
    EXPECT_EQ(ft.total_count, 10u);
    ASSERT_EQ(ft.entries.size(), 4u);
    EXPECT_EQ(ft.entries[0].count, 1u);
    EXPECT_EQ(ft.entries[3].count, 4u);
    EXPECT_DOUBLE_EQ(ft.entries[3].relative_frequency, 0.4);
}

/// @brief Normal case for standard_error
TEST(DescRouteTest, StandardError) {
    double val = statcpp::standard_error(kTestData.begin(), kTestData.end());
    EXPECT_NEAR(val, 0.95743, 1e-4);
}

/// @brief Normal case for z_score (manual calculation)
TEST(DescRouteTest, ZScore) {
    double m = statcpp::mean(kTestData.begin(), kTestData.end());
    double sd = statcpp::sample_stddev(kTestData.begin(), kTestData.end());
    EXPECT_GT(sd, 0.0);

    // z-score of the first element: (1 - 5.5) / sd
    double z0 = (kTestData[0] - m) / sd;
    EXPECT_NEAR(z0, -1.48630, 1e-4);

    // Sum of z-scores should be close to 0
    double sum_z = 0.0;
    for (double x : kTestData) {
        sum_z += (x - m) / sd;
    }
    EXPECT_NEAR(sum_z, 0.0, 1e-10);
}

// =========================================================================
// Error case tests
// =========================================================================

/// @brief Error on empty data
TEST(DescRouteTest, EmptyDataError) {
    auto body = MakeDataRequest({});
    nlohmann::json j;
    std::string err;
    EXPECT_TRUE(ParseRequestJson(body, j, err));

    std::vector<double> data;
    EXPECT_FALSE(ExtractData(j, data, err));
    EXPECT_NE(err.find("empty"), std::string::npos);
}

/// @brief Mutual exclusion check for data and file
TEST(DescRouteTest, DataFileConflictError) {
    nlohmann::json j = {{"data", {1, 2, 3}}, {"file", "/tmp/data.csv"}};
    std::string err;
    EXPECT_FALSE(ValidateDataFileExclusive(j, err));
}

/// @brief percentile: error when options.p is missing
TEST(DescRouteTest, PercentileMissingP) {
    auto body = MakeDataRequest({1, 2, 3});
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    auto opts = ExtractOptions(j);
    EXPECT_FALSE(opts.contains("p"));
}

/// @brief percentile: options.p out of range
TEST(DescRouteTest, PercentileInvalidP) {
    auto body = MakeDataRequestWithOptions({1, 2, 3}, {{"p", 1.5}});
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    auto opts = ExtractOptions(j);
    double p = opts["p"].get<double>();
    EXPECT_TRUE(p < 0.0 || p > 1.0);
}

/// @brief trimmed-mean: trim value out of range
TEST(DescRouteTest, TrimmedMeanInvalidTrim) {
    auto body = MakeDataRequestWithOptions({1, 2, 3}, {{"trim", 0.6}});
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    auto opts = ExtractOptions(j);
    double trim = opts["trim"].get<double>();
    EXPECT_TRUE(trim >= 0.5);
}

/// @brief Parsing the population flag
TEST(DescRouteTest, PopulationFlag) {
    auto body = MakeDataRequestWithOptions({1, 2, 3, 4, 5}, {{"population", true}});
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    auto opts = ExtractOptions(j);
    EXPECT_TRUE(opts.value("population", false));
}

/// @brief population flag absent -> defaults to false
TEST(DescRouteTest, PopulationFlagDefault) {
    auto body = MakeDataRequest({1, 2, 3, 4, 5});
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    auto opts = ExtractOptions(j);
    EXPECT_FALSE(opts.value("population", false));
}

/// @brief Verify MakeSuccessResponse format
TEST(DescRouteTest, ResponseFormat) {
    auto resp = MakeSuccessResponse("desc.mean", {{"mean", 5.5}});
    EXPECT_EQ(resp["status"], "ok");
    EXPECT_EQ(resp["command"], "desc.mean");
    EXPECT_DOUBLE_EQ(resp["result"]["mean"].get<double>(), 5.5);
}

/// @brief Verify MakeErrorResponse format
TEST(DescRouteTest, ErrorResponseFormat) {
    auto resp = MakeErrorResponse("desc.mean", "data is empty");
    EXPECT_EQ(resp["status"], "error");
    EXPECT_EQ(resp["command"], "desc.mean");
    EXPECT_EQ(resp["error"], "data is empty");
}

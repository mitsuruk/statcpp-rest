/**
 * @file test_json_helpers.cpp
 * @brief Unit tests for json_helpers.hpp
 *
 * Tests JSON request parsing, data extraction, validation,
 * and response construction functions.
 */

#include <gtest/gtest.h>

#include "json_helpers.hpp"

using namespace statcpp_rest;

// =========================================================================
// ParseRequestJson
// =========================================================================

/// @brief Normal case: valid JSON object
TEST(ParseRequestJsonTest, ValidJson) {
    nlohmann::json j;
    std::string err;
    EXPECT_TRUE(ParseRequestJson(R"({"data": [1, 2, 3]})", j, err));
    EXPECT_TRUE(j.contains("data"));
}

/// @brief Error case: empty body
TEST(ParseRequestJsonTest, EmptyBody) {
    nlohmann::json j;
    std::string err;
    EXPECT_FALSE(ParseRequestJson("", j, err));
    EXPECT_NE(err.find("empty"), std::string::npos);
}

/// @brief Error case: malformed JSON
TEST(ParseRequestJsonTest, MalformedJson) {
    nlohmann::json j;
    std::string err;
    EXPECT_FALSE(ParseRequestJson("{invalid", j, err));
    EXPECT_NE(err.find("invalid JSON"), std::string::npos);
}

/// @brief Error case: JSON array (not an object)
TEST(ParseRequestJsonTest, NotObject) {
    nlohmann::json j;
    std::string err;
    EXPECT_FALSE(ParseRequestJson("[1, 2, 3]", j, err));
    EXPECT_NE(err.find("object"), std::string::npos);
}

// =========================================================================
// ExtractData
// =========================================================================

/// @brief Normal case: extracting a numeric array
TEST(ExtractDataTest, ValidData) {
    auto j = nlohmann::json::parse(R"({"data": [1.0, 2.5, 3.0]})");
    std::vector<double> data;
    std::string err;
    EXPECT_TRUE(ExtractData(j, data, err));
    ASSERT_EQ(data.size(), 3u);
    EXPECT_DOUBLE_EQ(data[0], 1.0);
    EXPECT_DOUBLE_EQ(data[1], 2.5);
    EXPECT_DOUBLE_EQ(data[2], 3.0);
}

/// @brief Error case: missing data field
TEST(ExtractDataTest, MissingData) {
    auto j = nlohmann::json::parse(R"({"options": {}})");
    std::vector<double> data;
    std::string err;
    EXPECT_FALSE(ExtractData(j, data, err));
    EXPECT_NE(err.find("missing"), std::string::npos);
}

/// @brief Error case: data is not an array
TEST(ExtractDataTest, DataNotArray) {
    auto j = nlohmann::json::parse(R"({"data": "hello"})");
    std::vector<double> data;
    std::string err;
    EXPECT_FALSE(ExtractData(j, data, err));
    EXPECT_NE(err.find("array"), std::string::npos);
}

/// @brief Error case: empty array
TEST(ExtractDataTest, EmptyArray) {
    auto j = nlohmann::json::parse(R"({"data": []})");
    std::vector<double> data;
    std::string err;
    EXPECT_FALSE(ExtractData(j, data, err));
    EXPECT_NE(err.find("empty"), std::string::npos);
}

/// @brief Error case: contains non-numeric elements
TEST(ExtractDataTest, NonNumericElement) {
    auto j = nlohmann::json::parse(R"({"data": [1, "abc", 3]})");
    std::vector<double> data;
    std::string err;
    EXPECT_FALSE(ExtractData(j, data, err));
    EXPECT_NE(err.find("not a number"), std::string::npos);
}

// =========================================================================
// ExtractTwoSampleData
// =========================================================================

/// @brief Normal case: extracting two-sample data
TEST(ExtractTwoSampleTest, ValidData) {
    auto j = nlohmann::json::parse(R"({"data1": [1, 2, 3], "data2": [4, 5, 6]})");
    std::vector<double> d1, d2;
    std::string err;
    EXPECT_TRUE(ExtractTwoSampleData(j, d1, d2, err));
    ASSERT_EQ(d1.size(), 3u);
    ASSERT_EQ(d2.size(), 3u);
    EXPECT_DOUBLE_EQ(d1[0], 1.0);
    EXPECT_DOUBLE_EQ(d2[2], 6.0);
}

/// @brief Error case: only data1 provided
TEST(ExtractTwoSampleTest, MissingData2) {
    auto j = nlohmann::json::parse(R"({"data1": [1, 2]})");
    std::vector<double> d1, d2;
    std::string err;
    EXPECT_FALSE(ExtractTwoSampleData(j, d1, d2, err));
}

/// @brief Error case: empty data1
TEST(ExtractTwoSampleTest, EmptyData1) {
    auto j = nlohmann::json::parse(R"({"data1": [], "data2": [1, 2]})");
    std::vector<double> d1, d2;
    std::string err;
    EXPECT_FALSE(ExtractTwoSampleData(j, d1, d2, err));
}

// =========================================================================
// ExtractOptions
// =========================================================================

/// @brief Normal case: options field exists
TEST(ExtractOptionsTest, WithOptions) {
    auto j = nlohmann::json::parse(R"({"data": [1], "options": {"alpha": 0.05}})");
    auto opts = ExtractOptions(j);
    EXPECT_TRUE(opts.contains("alpha"));
    EXPECT_DOUBLE_EQ(opts["alpha"].get<double>(), 0.05);
}

/// @brief Normal case: options field absent -> returns empty object
TEST(ExtractOptionsTest, WithoutOptions) {
    auto j = nlohmann::json::parse(R"({"data": [1]})");
    auto opts = ExtractOptions(j);
    EXPECT_TRUE(opts.is_object());
    EXPECT_TRUE(opts.empty());
}

// =========================================================================
// ValidateDataFileExclusive
// =========================================================================

/// @brief Normal case: data only
TEST(DataFileExclusiveTest, DataOnly) {
    auto j = nlohmann::json::parse(R"({"data": [1, 2, 3]})");
    std::string err;
    EXPECT_TRUE(ValidateDataFileExclusive(j, err));
}

/// @brief Normal case: file only
TEST(DataFileExclusiveTest, FileOnly) {
    auto j = nlohmann::json::parse(R"({"file": "/path/to/data.csv", "col": "x"})");
    std::string err;
    EXPECT_TRUE(ValidateDataFileExclusive(j, err));
}

/// @brief Error case: data and file specified simultaneously
TEST(DataFileExclusiveTest, Conflict) {
    auto j = nlohmann::json::parse(R"({"data": [1], "file": "/path"})");
    std::string err;
    EXPECT_FALSE(ValidateDataFileExclusive(j, err));
    EXPECT_NE(err.find("mutually exclusive"), std::string::npos);
}

// =========================================================================
// MakeSuccessResponse / MakeErrorResponse
// =========================================================================

/// @brief Success response format
TEST(ResponseTest, SuccessFormat) {
    auto result = nlohmann::json{{"mean", 3.0}};
    auto resp = MakeSuccessResponse("desc.mean", result);
    EXPECT_EQ(resp["status"], "ok");
    EXPECT_EQ(resp["command"], "desc.mean");
    EXPECT_DOUBLE_EQ(resp["result"]["mean"].get<double>(), 3.0);
}

/// @brief Error response format
TEST(ResponseTest, ErrorFormat) {
    auto resp = MakeErrorResponse("desc.mean", "empty range");
    EXPECT_EQ(resp["status"], "error");
    EXPECT_EQ(resp["command"], "desc.mean");
    EXPECT_EQ(resp["error"], "empty range");
}

/**
 * @file test_anova_routes.cpp
 * @brief Integration tests for the anova category (analysis of variance) endpoints
 *
 * Combined test for json_helpers.hpp + routes/anova.hpp.
 */

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include <cmath>
#include <string>
#include <vector>

#include <statcpp/anova.hpp>

#include "json_helpers.hpp"
#include "routes/anova.hpp"

using namespace statcpp_rest;

// =========================================================================
// Test data
// =========================================================================

/// @brief 3-group data (clear difference)
static const std::vector<std::vector<double>> kGroups = {
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 9}
};

/// @brief 3-group data (no difference)
static const std::vector<std::vector<double>> kGroupsSame = {
    {5, 5, 5},
    {5, 5, 5},
    {5, 5, 5}
};

// =========================================================================
// Helper function tests
// =========================================================================

/// @brief AnovaRowToJson: field verification
TEST(AnovaRouteHelperTest, AnovaRowToJson) {
    auto result = statcpp::one_way_anova(kGroups);
    auto j = routes::AnovaRowToJson(result.between);
    EXPECT_TRUE(j.contains("source"));
    EXPECT_TRUE(j.contains("ss"));
    EXPECT_TRUE(j.contains("df"));
    EXPECT_TRUE(j.contains("ms"));
    EXPECT_TRUE(j.contains("f_statistic"));
    EXPECT_TRUE(j.contains("p_value"));
}

/// @brief AnovaResultToJson: field verification
TEST(AnovaRouteHelperTest, AnovaResultToJson) {
    auto result = statcpp::one_way_anova(kGroups);
    auto j = routes::AnovaResultToJson(result);
    EXPECT_TRUE(j.contains("between"));
    EXPECT_TRUE(j.contains("within"));
    EXPECT_TRUE(j.contains("grand_mean"));
    EXPECT_TRUE(j.contains("group_means"));
    EXPECT_TRUE(j.contains("group_sizes"));
}

/// @brief PosthocResultToJson: field verification
TEST(AnovaRouteHelperTest, PosthocResultToJson) {
    auto anova_result = statcpp::one_way_anova(kGroups);
    auto posthoc = statcpp::tukey_hsd(anova_result, kGroups, 0.05);
    auto j = routes::PosthocResultToJson(posthoc);
    EXPECT_TRUE(j.contains("method"));
    EXPECT_TRUE(j.contains("comparisons"));
    EXPECT_TRUE(j.contains("alpha"));
    EXPECT_TRUE(j.contains("mse"));
    EXPECT_TRUE(j.contains("df_error"));
}

/// @brief ExtractAnovaGroups: normal case
TEST(AnovaRouteHelperTest, ExtractAnovaGroups) {
    std::string body = R"({"groups":[[1,2,3],[4,5,6],[7,8,9]]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<std::vector<double>> groups;
    ASSERT_TRUE(routes::ExtractAnovaGroups(j, groups, err));
    ASSERT_EQ(groups.size(), 3u);
    EXPECT_EQ(groups[0].size(), 3u);
}

// =========================================================================
// Normal case tests
// =========================================================================

/// @brief one_way_anova: 3 groups (significant)
TEST(AnovaRouteTest, OnewaySignificant) {
    auto result = statcpp::one_way_anova(kGroups);
    EXPECT_GT(result.between.f_statistic, 0.0);
    EXPECT_LT(result.between.p_value, 0.05);
    EXPECT_EQ(result.n_groups, 3u);
    EXPECT_EQ(result.n_total, 9u);
    EXPECT_DOUBLE_EQ(result.grand_mean, 5.0);
}

/// @brief one_way_anova: SS decomposition check
TEST(AnovaRouteTest, OnewaySSDecomposition) {
    auto result = statcpp::one_way_anova(kGroups);
    EXPECT_NEAR(result.between.ss + result.within.ss, result.ss_total, 1e-10);
}

/// @brief one_way_anova: data with no difference
TEST(AnovaRouteTest, OnewayNoSignificance) {
    auto result = statcpp::one_way_anova(kGroupsSame);
    // F statistic is 0 or NaN (due to zero variance)
    EXPECT_NEAR(result.between.ss, 0.0, 1e-10);
}

/// @brief tukey_hsd: 3-group pairwise comparison
TEST(AnovaRouteTest, TukeyHSD) {
    auto anova_result = statcpp::one_way_anova(kGroups);
    auto posthoc = statcpp::tukey_hsd(anova_result, kGroups, 0.05);
    EXPECT_EQ(posthoc.method, "Tukey HSD");
    // 3 groups -> C(3,2) = 3 comparisons
    EXPECT_EQ(posthoc.comparisons.size(), 3u);
    // All pairs are significant
    for (const auto& c : posthoc.comparisons) {
        EXPECT_TRUE(c.significant);
    }
}

/// @brief tukey_hsd: alpha parameter
TEST(AnovaRouteTest, TukeyAlpha) {
    auto anova_result = statcpp::one_way_anova(kGroups);
    auto posthoc = statcpp::tukey_hsd(anova_result, kGroups, 0.01);
    EXPECT_DOUBLE_EQ(posthoc.alpha, 0.01);
}

/// @brief group_means order verification
TEST(AnovaRouteTest, GroupMeansOrder) {
    auto result = statcpp::one_way_anova(kGroups);
    EXPECT_DOUBLE_EQ(result.group_means[0], 2.0);
    EXPECT_DOUBLE_EQ(result.group_means[1], 5.0);
    EXPECT_DOUBLE_EQ(result.group_means[2], 8.0);
}

// =========================================================================
// Error case tests
// =========================================================================

/// @brief Error when groups is missing
TEST(AnovaRouteTest, MissingGroups) {
    std::string body = R"({"data":[1,2,3]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<std::vector<double>> groups;
    EXPECT_FALSE(routes::ExtractAnovaGroups(j, groups, err));
}

/// @brief Error when groups has only 1 group
TEST(AnovaRouteTest, SingleGroup) {
    std::string body = R"({"groups":[[1,2,3]]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<std::vector<double>> groups;
    EXPECT_FALSE(routes::ExtractAnovaGroups(j, groups, err));
}

/// @brief Empty group in groups
TEST(AnovaRouteTest, EmptyGroup) {
    std::string body = R"({"groups":[[1,2,3],[]]})";
    nlohmann::json j;
    std::string err;
    ASSERT_TRUE(ParseRequestJson(body, j, err));

    std::vector<std::vector<double>> groups;
    EXPECT_FALSE(routes::ExtractAnovaGroups(j, groups, err));
}

/// @brief Response format verification
TEST(AnovaRouteTest, ResponseFormat) {
    auto anova_result = statcpp::one_way_anova(kGroups);
    auto resp = MakeSuccessResponse("anova.oneway", routes::AnovaResultToJson(anova_result));
    EXPECT_EQ(resp["status"], "ok");
    EXPECT_EQ(resp["command"], "anova.oneway");
    EXPECT_TRUE(resp["result"].contains("between"));
}

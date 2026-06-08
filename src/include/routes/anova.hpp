/**
 * @file routes/anova.hpp
 * @brief Route registration for the anova category (analysis of variance)
 *
 * 2 endpoints:
 *   POST /api/anova/oneway, posthoc-tukey
 */

#pragma once

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <string>
#include <vector>

#include <statcpp/anova.hpp>

#include "json_helpers.hpp"

namespace statcpp_rest {
namespace routes {

// =========================================================================
// Helper functions
// =========================================================================

/**
 * @brief Convert anova_row to JSON
 * @param row ANOVA row
 * @return JSON object
 */
inline nlohmann::json AnovaRowToJson(const statcpp::anova_row& row) {
    return {
        {"source",      row.source},
        {"ss",          row.ss},
        {"df",          row.df},
        {"ms",          row.ms},
        {"f_statistic", row.f_statistic},
        {"p_value",     row.p_value}
    };
}

/**
 * @brief Convert one_way_anova_result to JSON
 * @param r ANOVA result
 * @return JSON object
 */
inline nlohmann::json AnovaResultToJson(const statcpp::one_way_anova_result& r) {
    return {
        {"between",     AnovaRowToJson(r.between)},
        {"within",      AnovaRowToJson(r.within)},
        {"ss_total",    r.ss_total},
        {"df_total",    r.df_total},
        {"n_groups",    r.n_groups},
        {"n_total",     r.n_total},
        {"grand_mean",  r.grand_mean},
        {"group_means", r.group_means},
        {"group_sizes", r.group_sizes}
    };
}

/**
 * @brief Convert posthoc_comparison to JSON
 * @param c Post-hoc comparison
 * @return JSON object
 */
inline nlohmann::json ComparisonToJson(const statcpp::posthoc_comparison& c) {
    return {
        {"group1",      c.group1},
        {"group2",      c.group2},
        {"mean_diff",   c.mean_diff},
        {"se",          c.se},
        {"statistic",   c.statistic},
        {"p_value",     c.p_value},
        {"lower",       c.lower},
        {"upper",       c.upper},
        {"significant", c.significant}
    };
}

/**
 * @brief Convert posthoc_result to JSON
 * @param r Post-hoc test result
 * @return JSON object
 */
inline nlohmann::json PosthocResultToJson(const statcpp::posthoc_result& r) {
    nlohmann::json comparisons = nlohmann::json::array();
    for (const auto& c : r.comparisons) {
        comparisons.push_back(ComparisonToJson(c));
    }
    return {
        {"method",      r.method},
        {"comparisons", comparisons},
        {"alpha",       r.alpha},
        {"mse",         r.mse},
        {"df_error",    r.df_error}
    };
}

/**
 * @brief Extract groups (multi-group data) from JSON
 * @param j Parsed JSON ("groups" field: 2D array)
 * @param[out] groups Group data
 * @param[out] error_msg Error message
 * @return true on success
 */
inline bool ExtractAnovaGroups(const nlohmann::json& j,
                               std::vector<std::vector<double>>& groups,
                               std::string& error_msg) {
    if (!j.contains("groups")) {
        error_msg = "missing 'groups' field";
        return false;
    }
    const auto& jg = j["groups"];
    if (!jg.is_array() || jg.size() < 2) {
        error_msg = "'groups' must be an array with at least 2 groups";
        return false;
    }
    groups.clear();
    groups.reserve(jg.size());
    for (std::size_t i = 0; i < jg.size(); ++i) {
        if (!jg[i].is_array() || jg[i].empty()) {
            error_msg = "'groups[" + std::to_string(i) + "]' must be a non-empty array";
            return false;
        }
        std::vector<double> g;
        g.reserve(jg[i].size());
        for (std::size_t k = 0; k < jg[i].size(); ++k) {
            if (!jg[i][k].is_number()) {
                error_msg = "'groups[" + std::to_string(i) + "][" + std::to_string(k)
                            + "]' is not a number";
                return false;
            }
            g.push_back(jg[i][k].get<double>());
        }
        groups.push_back(std::move(g));
    }
    return true;
}

// =========================================================================
// Route registration
// =========================================================================

/**
 * @brief Register all routes for the anova category
 * @param svr httplib::Server
 */
inline void RegisterAnovaRoutes(httplib::Server& svr) {

    // POST /api/anova/oneway — One-way ANOVA
    // Request: {"groups": [[g1...], [g2...], [g3...]]}
    svr.Post("/api/anova/oneway",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) {
                SendError(res, "anova.oneway", err);
                return;
            }
            std::vector<std::vector<double>> groups;
            if (!ExtractAnovaGroups(j, groups, err)) {
                SendError(res, "anova.oneway", err);
                return;
            }
            auto result = statcpp::one_way_anova(groups);
            SendSuccess(res, "anova.oneway", AnovaResultToJson(result));
        });

    // POST /api/anova/posthoc-tukey — Tukey HSD post-hoc test
    // Request: {"groups": [[g1...], [g2...], [g3...]], "options": {"alpha": 0.05}}
    svr.Post("/api/anova/posthoc-tukey",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) {
                SendError(res, "anova.posthoc-tukey", err);
                return;
            }
            std::vector<std::vector<double>> groups;
            if (!ExtractAnovaGroups(j, groups, err)) {
                SendError(res, "anova.posthoc-tukey", err);
                return;
            }
            auto opts = ExtractOptions(j);
            double alpha = opts.value("alpha", 0.05);

            auto anova_result = statcpp::one_way_anova(groups);
            auto posthoc = statcpp::tukey_hsd(anova_result, groups, alpha);
            SendSuccess(res, "anova.posthoc-tukey", PosthocResultToJson(posthoc));
        });
}

}  // namespace routes
}  // namespace statcpp_rest

/**
 * @file routes/multiple.hpp
 * @brief Route registration for the multiple category (multiple testing correction)
 *
 * 3 endpoints:
 *   POST /api/multiple/bonferroni, holm, bh
 */

#pragma once

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <string>
#include <vector>

#include <statcpp/parametric_tests.hpp>

#include "json_helpers.hpp"

namespace statcpp_rest {
namespace routes {

// =========================================================================
// Helper functions
// =========================================================================

/**
 * @brief Extract p_values array from JSON
 * @param j Parsed JSON ("p_values" field)
 * @param[out] p_values Vector of p-values
 * @param[out] error_msg Error message
 * @return true on success
 */
inline bool ExtractPValues(const nlohmann::json& j,
                           std::vector<double>& p_values,
                           std::string& error_msg) {
    if (!j.contains("p_values")) {
        error_msg = "missing 'p_values' field";
        return false;
    }
    const auto& pv = j["p_values"];
    if (!pv.is_array() || pv.empty()) {
        error_msg = "'p_values' must be a non-empty array";
        return false;
    }
    p_values.clear();
    p_values.reserve(pv.size());
    for (std::size_t i = 0; i < pv.size(); ++i) {
        if (!pv[i].is_number()) {
            error_msg = "'p_values[" + std::to_string(i) + "]' is not a number";
            return false;
        }
        p_values.push_back(pv[i].get<double>());
    }
    return true;
}

// =========================================================================
// Route registration
// =========================================================================

/**
 * @brief Register all routes for the multiple category
 * @param svr httplib::Server
 */
inline void RegisterMultipleRoutes(httplib::Server& svr) {

    // POST /api/multiple/bonferroni — Bonferroni correction
    // Request: {"p_values": [0.01, 0.04, 0.03]}
    svr.Post("/api/multiple/bonferroni",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) {
                SendError(res, "multiple.bonferroni", err);
                return;
            }
            std::vector<double> p_values;
            if (!ExtractPValues(j, p_values, err)) {
                SendError(res, "multiple.bonferroni", err);
                return;
            }
            auto corrected = statcpp::bonferroni_correction(p_values);
            SendSuccess(res, "multiple.bonferroni", {
                {"original", p_values},
                {"corrected", corrected}
            });
        });

    // POST /api/multiple/holm — Holm correction
    // Request: {"p_values": [0.01, 0.04, 0.03]}
    svr.Post("/api/multiple/holm",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) {
                SendError(res, "multiple.holm", err);
                return;
            }
            std::vector<double> p_values;
            if (!ExtractPValues(j, p_values, err)) {
                SendError(res, "multiple.holm", err);
                return;
            }
            auto corrected = statcpp::holm_correction(p_values);
            SendSuccess(res, "multiple.holm", {
                {"original", p_values},
                {"corrected", corrected}
            });
        });

    // POST /api/multiple/bh — Benjamini-Hochberg correction (FDR)
    // Request: {"p_values": [0.01, 0.04, 0.03]}
    svr.Post("/api/multiple/bh",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) {
                SendError(res, "multiple.bh", err);
                return;
            }
            std::vector<double> p_values;
            if (!ExtractPValues(j, p_values, err)) {
                SendError(res, "multiple.bh", err);
                return;
            }
            auto corrected = statcpp::benjamini_hochberg_correction(p_values);
            SendSuccess(res, "multiple.bh", {
                {"original", p_values},
                {"corrected", corrected}
            });
        });
}

}  // namespace routes
}  // namespace statcpp_rest

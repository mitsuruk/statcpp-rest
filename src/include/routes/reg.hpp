/**
 * @file routes/reg.hpp
 * @brief Route registration for the reg category (regression analysis)
 *
 * 5 endpoints:
 *   POST /api/reg/simple, multiple, predict, residuals, vif
 */

#pragma once

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <string>
#include <vector>

#include <statcpp/linear_regression.hpp>

#include "json_helpers.hpp"

namespace statcpp_rest {
namespace routes {

// =========================================================================
// Helper functions
// =========================================================================

/**
 * @brief Convert simple_regression_result to JSON
 * @param r Simple regression result
 * @return JSON object
 */
inline nlohmann::json SimpleResultToJson(const statcpp::simple_regression_result& r) {
    return {
        {"intercept",      r.intercept},
        {"slope",          r.slope},
        {"intercept_se",   r.intercept_se},
        {"slope_se",       r.slope_se},
        {"intercept_t",    r.intercept_t},
        {"slope_t",        r.slope_t},
        {"intercept_p",    r.intercept_p},
        {"slope_p",        r.slope_p},
        {"r_squared",      r.r_squared},
        {"adj_r_squared",  r.adj_r_squared},
        {"residual_se",    r.residual_se},
        {"f_statistic",    r.f_statistic},
        {"f_p_value",      r.f_p_value},
        {"df_regression",  r.df_regression},
        {"df_residual",    r.df_residual},
        {"ss_total",       r.ss_total},
        {"ss_regression",  r.ss_regression},
        {"ss_residual",    r.ss_residual}
    };
}

/**
 * @brief Convert multiple_regression_result to JSON
 * @param r Multiple regression result
 * @return JSON object
 */
inline nlohmann::json MultipleResultToJson(const statcpp::multiple_regression_result& r) {
    return {
        {"coefficients",   r.coefficients},
        {"coefficient_se", r.coefficient_se},
        {"t_statistics",   r.t_statistics},
        {"p_values",       r.p_values},
        {"r_squared",      r.r_squared},
        {"adj_r_squared",  r.adj_r_squared},
        {"residual_se",    r.residual_se},
        {"f_statistic",    r.f_statistic},
        {"f_p_value",      r.f_p_value},
        {"df_regression",  r.df_regression},
        {"df_residual",    r.df_residual},
        {"ss_total",       r.ss_total},
        {"ss_regression",  r.ss_regression},
        {"ss_residual",    r.ss_residual}
    };
}

/**
 * @brief Convert residual_diagnostics to JSON
 * @param d Residual diagnostics result
 * @return JSON object
 */
inline nlohmann::json DiagnosticsToJson(const statcpp::residual_diagnostics& d) {
    return {
        {"residuals",              d.residuals},
        {"standardized_residuals", d.standardized_residuals},
        {"studentized_residuals",  d.studentized_residuals},
        {"hat_values",             d.hat_values},
        {"cooks_distance",         d.cooks_distance},
        {"durbin_watson",          d.durbin_watson}
    };
}

/**
 * @brief Extract predictor matrix X from JSON
 * @param j Parsed JSON ("X" field: 2D array)
 * @param[out] X Predictor matrix (array of row vectors, n x p)
 * @param[out] error_msg Error message
 * @return true on success
 *
 * JSON format: "X": [[x11, x12, ...], [x21, x22, ...], ...]
 * Each inner array represents the predictor values for one observation (row).
 * Example: 5 observations x 2 predictors -> "X": [[1,2],[2,3],[3,4],[4,5],[5,6]]
 */
inline bool ExtractMatrixX(const nlohmann::json& j,
                           std::vector<std::vector<double>>& X,
                           std::string& error_msg) {
    if (!j.contains("X")) {
        error_msg = "missing 'X' field (predictor matrix)";
        return false;
    }
    const auto& jx = j["X"];
    if (!jx.is_array() || jx.empty()) {
        error_msg = "'X' must be a non-empty 2D array";
        return false;
    }
    X.clear();
    X.reserve(jx.size());
    for (std::size_t i = 0; i < jx.size(); ++i) {
        if (!jx[i].is_array() || jx[i].empty()) {
            error_msg = "'X[" + std::to_string(i) + "]' must be a non-empty array";
            return false;
        }
        std::vector<double> row;
        row.reserve(jx[i].size());
        for (std::size_t k = 0; k < jx[i].size(); ++k) {
            if (!jx[i][k].is_number()) {
                error_msg = "'X[" + std::to_string(i) + "][" + std::to_string(k) + "]' is not a number";
                return false;
            }
            row.push_back(jx[i][k].get<double>());
        }
        X.push_back(std::move(row));
    }
    return true;
}

/**
 * @brief Extract response variable y from JSON
 * @param j Parsed JSON ("y" field)
 * @param[out] y Response variable vector
 * @param[out] error_msg Error message
 * @return true on success
 */
inline bool ExtractY(const nlohmann::json& j,
                     std::vector<double>& y,
                     std::string& error_msg) {
    if (!j.contains("y")) {
        error_msg = "missing 'y' field (response variable)";
        return false;
    }
    const auto& jy = j["y"];
    if (!jy.is_array() || jy.empty()) {
        error_msg = "'y' must be a non-empty array";
        return false;
    }
    y.clear();
    y.reserve(jy.size());
    for (std::size_t i = 0; i < jy.size(); ++i) {
        if (!jy[i].is_number()) {
            error_msg = "'y[" + std::to_string(i) + "]' is not a number";
            return false;
        }
        y.push_back(jy[i].get<double>());
    }
    return true;
}

// =========================================================================
// Route registration
// =========================================================================

/**
 * @brief Register all routes for the reg category
 * @param svr httplib::Server
 */
inline void RegisterRegRoutes(httplib::Server& svr) {

    // POST /api/reg/simple — Simple linear regression
    // Request: {"data1": [x...], "data2": [y...]}
    svr.Post("/api/reg/simple",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) {
                SendError(res, "reg.simple", err);
                return;
            }
            std::vector<double> x, y;
            if (!ExtractTwoSampleData(j, x, y, err)) {
                SendError(res, "reg.simple", err);
                return;
            }
            auto result = statcpp::simple_linear_regression(
                x.begin(), x.end(), y.begin(), y.end());
            SendSuccess(res, "reg.simple", SimpleResultToJson(result));
        });

    // POST /api/reg/multiple — Multiple linear regression
    // Request: {"X": [[x11,x12,...], [x21,x22,...], ...], "y": [y...]}
    // X is an n x p matrix (each row is the predictor values for one observation)
    svr.Post("/api/reg/multiple",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) {
                SendError(res, "reg.multiple", err);
                return;
            }
            std::vector<std::vector<double>> X;
            std::vector<double> y;
            if (!ExtractMatrixX(j, X, err)) {
                SendError(res, "reg.multiple", err);
                return;
            }
            if (!ExtractY(j, y, err)) {
                SendError(res, "reg.multiple", err);
                return;
            }
            auto result = statcpp::multiple_linear_regression(X, y);
            SendSuccess(res, "reg.multiple", MultipleResultToJson(result));
        });

    // POST /api/reg/predict — Prediction (simple / multiple regression)
    // Simple: {"data1": [x...], "data2": [y...], "x_new": 5.0, "options": {"interval": true}}
    // Multiple: {"X": [[x11,x12,...], ...], "y": [y...], "x_new": [v1, v2, ...]}
    svr.Post("/api/reg/predict",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) {
                SendError(res, "reg.predict", err);
                return;
            }
            auto opts = ExtractOptions(j);
            double confidence = opts.value("confidence", 0.95);

            // Multiple regression: X + y + x_new (array)
            if (j.contains("X")) {
                std::vector<std::vector<double>> X;
                std::vector<double> y;
                if (!ExtractMatrixX(j, X, err)) {
                    SendError(res, "reg.predict", err);
                    return;
                }
                if (!ExtractY(j, y, err)) {
                    SendError(res, "reg.predict", err);
                    return;
                }
                if (!j.contains("x_new") || !j["x_new"].is_array()) {
                    SendError(res, "reg.predict", "missing 'x_new' array for multiple regression");
                    return;
                }
                std::vector<double> x_new;
                for (const auto& v : j["x_new"]) {
                    if (!v.is_number()) {
                        SendError(res, "reg.predict", "'x_new' elements must be numbers");
                        return;
                    }
                    x_new.push_back(v.get<double>());
                }
                auto model = statcpp::multiple_linear_regression(X, y);
                double pred = statcpp::predict(model, x_new);
                SendSuccess(res, "reg.predict", {{"prediction", pred}});
                return;
            }

            // Simple regression: data1 + data2 + x_new (scalar)
            std::vector<double> x, y;
            if (!ExtractTwoSampleData(j, x, y, err)) {
                SendError(res, "reg.predict", err);
                return;
            }
            if (!j.contains("x_new") || !j["x_new"].is_number()) {
                SendError(res, "reg.predict", "missing 'x_new' (number) for simple regression");
                return;
            }
            double x_new = j["x_new"].get<double>();
            auto model = statcpp::simple_linear_regression(
                x.begin(), x.end(), y.begin(), y.end());
            double pred = statcpp::predict(model, x_new);

            nlohmann::json result = {{"prediction", pred}};

            // Prediction interval / Confidence interval for the mean
            bool want_interval = opts.value("interval", false);
            if (want_interval) {
                auto pi = statcpp::prediction_interval_simple(
                    model, x.begin(), x.end(), x_new, confidence);
                result["prediction_interval"] = {
                    {"lower", pi.lower},
                    {"upper", pi.upper},
                    {"se_prediction", pi.se_prediction}
                };
                auto ci = statcpp::confidence_interval_mean(
                    model, x.begin(), x.end(), x_new, confidence);
                result["confidence_interval_mean"] = {
                    {"lower", ci.lower},
                    {"upper", ci.upper},
                    {"se_prediction", ci.se_prediction}
                };
            }
            SendSuccess(res, "reg.predict", result);
        });

    // POST /api/reg/residuals — Residual diagnostics
    // Simple: {"data1": [x...], "data2": [y...]}
    // Multiple: {"X": [[x11,x12,...], ...], "y": [y...]}
    svr.Post("/api/reg/residuals",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) {
                SendError(res, "reg.residuals", err);
                return;
            }

            // Multiple regression
            if (j.contains("X")) {
                std::vector<std::vector<double>> X;
                std::vector<double> y;
                if (!ExtractMatrixX(j, X, err)) {
                    SendError(res, "reg.residuals", err);
                    return;
                }
                if (!ExtractY(j, y, err)) {
                    SendError(res, "reg.residuals", err);
                    return;
                }
                auto model = statcpp::multiple_linear_regression(X, y);
                auto diag = statcpp::compute_residual_diagnostics(model, X, y);
                SendSuccess(res, "reg.residuals", DiagnosticsToJson(diag));
                return;
            }

            // Simple regression
            std::vector<double> x, y;
            if (!ExtractTwoSampleData(j, x, y, err)) {
                SendError(res, "reg.residuals", err);
                return;
            }
            auto model = statcpp::simple_linear_regression(
                x.begin(), x.end(), y.begin(), y.end());
            auto diag = statcpp::compute_residual_diagnostics(
                model, x.begin(), x.end(), y.begin(), y.end());
            SendSuccess(res, "reg.residuals", DiagnosticsToJson(diag));
        });

    // POST /api/reg/vif — Variance Inflation Factor (VIF)
    // Request: {"X": [[col1...], [col2...], ...]}
    svr.Post("/api/reg/vif",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) {
                SendError(res, "reg.vif", err);
                return;
            }
            std::vector<std::vector<double>> X;
            if (!ExtractMatrixX(j, X, err)) {
                SendError(res, "reg.vif", err);
                return;
            }
            auto vif = statcpp::compute_vif(X);
            SendSuccess(res, "reg.vif", {{"vif", vif}});
        });
}

}  // namespace routes
}  // namespace statcpp_rest

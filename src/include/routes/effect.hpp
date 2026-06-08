/**
 * @file routes/effect.hpp
 * @brief Route registration for the effect category (effect size)
 *
 * 7 endpoints:
 *   POST /api/effect/cohens-d, hedges-g, glass-delta,
 *        cohens-h, odds-ratio, risk-ratio, eta-squared
 */

#pragma once

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <cmath>
#include <string>
#include <vector>

#include <statcpp/effect_size.hpp>

#include "json_helpers.hpp"

namespace statcpp_rest {
namespace routes {

/**
 * @brief Convert effect_size_magnitude to string
 * @param m effect_size_magnitude enum
 * @return String representation
 */
inline std::string MagnitudeToString(statcpp::effect_size_magnitude m) {
    switch (m) {
        case statcpp::effect_size_magnitude::negligible: return "negligible";
        case statcpp::effect_size_magnitude::small:      return "small";
        case statcpp::effect_size_magnitude::medium:     return "medium";
        case statcpp::effect_size_magnitude::large:      return "large";
    }
    return "unknown";
}

/**
 * @brief Register all routes for the effect category
 * @param svr httplib::Server
 */
inline void RegisterEffectRoutes(httplib::Server& svr) {

    // POST /api/effect/cohens-d — Cohen's d (1-sample / 2-sample)
    svr.Post("/api/effect/cohens-d",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "effect.cohens-d", err); return; }

            auto opts = ExtractOptions(j);

            if (j.contains("data1") && j.contains("data2")) {
                // Two-sample
                std::vector<double> d1, d2;
                if (!ExtractTwoSampleData(j, d1, d2, err)) { SendError(res, "effect.cohens-d", err); return; }

                double val = statcpp::cohens_d_two_sample(d1.begin(), d1.end(), d2.begin(), d2.end());
                auto interp = MagnitudeToString(statcpp::interpret_cohens_d(val));
                SendSuccess(res, "effect.cohens-d", {
                    {"d", val}, {"type", "two-sample"}, {"interpretation", interp}
                });
            } else {
                // One-sample
                std::vector<double> data;
                if (!ExtractData(j, data, err)) { SendError(res, "effect.cohens-d", err); return; }

                double mu0 = opts.value("mu", 0.0);
                double val;
                if (opts.contains("sigma") && opts["sigma"].is_number()) {
                    val = statcpp::cohens_d(data.begin(), data.end(), mu0, opts["sigma"].get<double>());
                } else {
                    val = statcpp::cohens_d(data.begin(), data.end(), mu0);
                }
                auto interp = MagnitudeToString(statcpp::interpret_cohens_d(val));
                SendSuccess(res, "effect.cohens-d", {
                    {"d", val}, {"type", "one-sample"}, {"mu", mu0}, {"interpretation", interp}
                });
            }
        });

    // POST /api/effect/hedges-g — Hedges' g (1-sample / 2-sample)
    svr.Post("/api/effect/hedges-g",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "effect.hedges-g", err); return; }

            auto opts = ExtractOptions(j);

            if (j.contains("data1") && j.contains("data2")) {
                // Two-sample
                std::vector<double> d1, d2;
                if (!ExtractTwoSampleData(j, d1, d2, err)) { SendError(res, "effect.hedges-g", err); return; }

                double val = statcpp::hedges_g_two_sample(d1.begin(), d1.end(), d2.begin(), d2.end());
                auto interp = MagnitudeToString(statcpp::interpret_cohens_d(val));
                SendSuccess(res, "effect.hedges-g", {
                    {"g", val}, {"type", "two-sample"}, {"interpretation", interp}
                });
            } else {
                // One-sample
                std::vector<double> data;
                if (!ExtractData(j, data, err)) { SendError(res, "effect.hedges-g", err); return; }

                double mu0 = opts.value("mu", 0.0);
                double val = statcpp::hedges_g(data.begin(), data.end(), mu0);
                auto interp = MagnitudeToString(statcpp::interpret_cohens_d(val));
                SendSuccess(res, "effect.hedges-g", {
                    {"g", val}, {"type", "one-sample"}, {"mu", mu0}, {"interpretation", interp}
                });
            }
        });

    // POST /api/effect/glass-delta — Glass's delta
    svr.Post("/api/effect/glass-delta",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "effect.glass-delta", err); return; }

            std::vector<double> d1, d2;
            if (!ExtractTwoSampleData(j, d1, d2, err)) { SendError(res, "effect.glass-delta", err); return; }

            // data1 = control group, data2 = treatment group
            double val = statcpp::glass_delta(d1.begin(), d1.end(), d2.begin(), d2.end());
            auto interp = MagnitudeToString(statcpp::interpret_cohens_d(val));
            SendSuccess(res, "effect.glass-delta", {
                {"delta", val}, {"interpretation", interp}
            });
        });

    // POST /api/effect/cohens-h — Cohen's h (effect size for difference in proportions)
    svr.Post("/api/effect/cohens-h",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "effect.cohens-h", err); return; }

            if (!j.contains("p1") || !j.contains("p2") ||
                !j["p1"].is_number() || !j["p2"].is_number()) {
                SendError(res, "effect.cohens-h", "requires 'p1' and 'p2' (proportions)"); return;
            }
            double p1 = j["p1"].get<double>();
            double p2 = j["p2"].get<double>();

            double val = statcpp::cohens_h(p1, p2);
            SendSuccess(res, "effect.cohens-h", {
                {"h", val}, {"p1", p1}, {"p2", p2}
            });
        });

    // POST /api/effect/odds-ratio — Odds ratio
    svr.Post("/api/effect/odds-ratio",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "effect.odds-ratio", err); return; }

            if (!j.contains("a") || !j.contains("b") ||
                !j.contains("c") || !j.contains("d")) {
                SendError(res, "effect.odds-ratio",
                    "requires 'a', 'b', 'c', 'd' (2x2 table cells)"); return;
            }
            double a = j["a"].get<double>();
            double b = j["b"].get<double>();
            double c = j["c"].get<double>();
            double d = j["d"].get<double>();

            double val = statcpp::odds_ratio(a, b, c, d);
            SendSuccess(res, "effect.odds-ratio", {
                {"odds_ratio", val}, {"a", a}, {"b", b}, {"c", c}, {"d", d}
            });
        });

    // POST /api/effect/risk-ratio — Risk ratio (relative risk)
    svr.Post("/api/effect/risk-ratio",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "effect.risk-ratio", err); return; }

            if (!j.contains("a") || !j.contains("b") ||
                !j.contains("c") || !j.contains("d")) {
                SendError(res, "effect.risk-ratio",
                    "requires 'a', 'b', 'c', 'd' (2x2 table cells)"); return;
            }
            double a = j["a"].get<double>();
            double b = j["b"].get<double>();
            double c = j["c"].get<double>();
            double d = j["d"].get<double>();

            double val = statcpp::risk_ratio(a, b, c, d);
            SendSuccess(res, "effect.risk-ratio", {
                {"risk_ratio", val}, {"a", a}, {"b", b}, {"c", c}, {"d", d}
            });
        });

    // POST /api/effect/eta-squared — Eta-squared / Omega-squared
    svr.Post("/api/effect/eta-squared",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "effect.eta-squared", err); return; }

            if (!j.contains("ss_effect") || !j.contains("ss_total")) {
                SendError(res, "effect.eta-squared",
                    "requires 'ss_effect' and 'ss_total'"); return;
            }
            double ss_effect = j["ss_effect"].get<double>();
            double ss_total = j["ss_total"].get<double>();

            double eta2 = statcpp::eta_squared(ss_effect, ss_total);
            auto interp = MagnitudeToString(statcpp::interpret_eta_squared(eta2));

            nlohmann::json result = {
                {"eta_squared", eta2},
                {"interpretation", interp}
            };

            // Also compute omega-squared (if ms_error and df_effect are provided)
            if (j.contains("ms_error") && j.contains("df_effect")) {
                double ms_error = j["ms_error"].get<double>();
                double df_effect = j["df_effect"].get<double>();
                double omega2 = statcpp::omega_squared(ss_effect, ss_total, ms_error, df_effect);
                result["omega_squared"] = omega2;
            }

            SendSuccess(res, "effect.eta-squared", result);
        });
}

}  // namespace routes
}  // namespace statcpp_rest

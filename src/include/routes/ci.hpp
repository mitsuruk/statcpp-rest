/**
 * @file routes/ci.hpp
 * @brief Route registration for the ci category (confidence intervals)
 *
 * 5 endpoints:
 *   POST /api/ci/mean, prop, diff, var, sample-size
 */

#pragma once

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <cstddef>
#include <string>
#include <vector>

#include <statcpp/estimation.hpp>

#include "json_helpers.hpp"

namespace statcpp_rest {
namespace routes {

/**
 * @brief Convert confidence_interval to JSON
 * @param ci confidence_interval struct
 * @return JSON object
 */
inline nlohmann::json CiToJson(const statcpp::confidence_interval& ci) {
    return {
        {"lower", ci.lower},
        {"upper", ci.upper},
        {"point_estimate", ci.point_estimate},
        {"confidence_level", ci.confidence_level}
    };
}

/**
 * @brief Register all routes for the ci category
 * @param svr httplib::Server
 */
inline void RegisterCiRoutes(httplib::Server& svr) {

    // POST /api/ci/mean — Confidence interval for the mean (t-based / z-based)
    svr.Post("/api/ci/mean",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "ci.mean", err); return; }
            if (!ValidateDataFileExclusive(j, err)) { SendError(res, "ci.mean", err); return; }
            if (!ExtractData(j, data, err)) { SendError(res, "ci.mean", err); return; }

            auto opts = ExtractOptions(j);
            double confidence = opts.value("confidence", 0.95);

            if (opts.contains("sigma") && opts["sigma"].is_number()) {
                // z-based (known population standard deviation)
                double sigma = opts["sigma"].get<double>();
                auto ci = statcpp::ci_mean_z(data.begin(), data.end(), sigma, confidence);
                auto result = CiToJson(ci);
                result["method"] = "z";
                result["sigma"] = sigma;
                SendSuccess(res, "ci.mean", result);
            } else {
                // t-based (default)
                auto ci = statcpp::ci_mean(data.begin(), data.end(), confidence);
                auto result = CiToJson(ci);
                result["method"] = "t";
                SendSuccess(res, "ci.mean", result);
            }
        });

    // POST /api/ci/prop — Confidence interval for proportion (Wilson method)
    svr.Post("/api/ci/prop",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "ci.prop", err); return; }

            if (!j.contains("successes") || !j.contains("trials")) {
                SendError(res, "ci.prop", "requires 'successes' and 'trials'"); return;
            }
            auto successes = j["successes"].get<std::size_t>();
            auto trials = j["trials"].get<std::size_t>();

            auto opts = ExtractOptions(j);
            double confidence = opts.value("confidence", 0.95);

            auto ci = statcpp::ci_proportion_wilson(successes, trials, confidence);
            auto result = CiToJson(ci);
            result["successes"] = successes;
            result["trials"] = trials;
            SendSuccess(res, "ci.prop", result);
        });

    // POST /api/ci/diff — Confidence interval for two-sample mean difference (pooled / welch)
    svr.Post("/api/ci/diff",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "ci.diff", err); return; }

            std::vector<double> d1, d2;
            if (!ExtractTwoSampleData(j, d1, d2, err)) { SendError(res, "ci.diff", err); return; }

            auto opts = ExtractOptions(j);
            double confidence = opts.value("confidence", 0.95);
            bool welch = opts.value("welch", false);

            statcpp::confidence_interval ci;
            if (welch) {
                ci = statcpp::ci_mean_diff_welch(d1.begin(), d1.end(),
                                                  d2.begin(), d2.end(), confidence);
            } else {
                ci = statcpp::ci_mean_diff(d1.begin(), d1.end(),
                                            d2.begin(), d2.end(), confidence);
            }
            auto result = CiToJson(ci);
            result["method"] = welch ? "welch" : "pooled";
            SendSuccess(res, "ci.diff", result);
        });

    // POST /api/ci/var — Confidence interval for variance
    svr.Post("/api/ci/var",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "ci.var", err); return; }
            if (!ValidateDataFileExclusive(j, err)) { SendError(res, "ci.var", err); return; }
            if (!ExtractData(j, data, err)) { SendError(res, "ci.var", err); return; }

            auto opts = ExtractOptions(j);
            double confidence = opts.value("confidence", 0.95);

            auto ci = statcpp::ci_variance(data.begin(), data.end(), confidence);
            SendSuccess(res, "ci.var", CiToJson(ci));
        });

    // POST /api/ci/sample-size — Required sample size calculation
    svr.Post("/api/ci/sample-size",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "ci.sample-size", err); return; }

            auto opts = ExtractOptions(j);
            if (!opts.contains("moe") || !opts["moe"].is_number()) {
                SendError(res, "ci.sample-size", "options.moe (margin of error) is required"); return;
            }
            double moe = opts["moe"].get<double>();
            double confidence = opts.value("confidence", 0.95);
            std::string type = opts.value("type", "proportion");

            if (type == "mean") {
                // Mean estimation: sigma required
                if (!opts.contains("sigma") || !opts["sigma"].is_number()) {
                    SendError(res, "ci.sample-size", "options.sigma is required for type='mean'"); return;
                }
                double sigma = opts["sigma"].get<double>();
                auto n = statcpp::sample_size_for_moe_mean(moe, sigma, confidence);
                SendSuccess(res, "ci.sample-size", {
                    {"n", n}, {"type", "mean"}, {"moe", moe},
                    {"sigma", sigma}, {"confidence", confidence}
                });
            } else {
                // Proportion estimation (default)
                double p_estimate = opts.value("p_estimate", 0.5);
                auto n = statcpp::sample_size_for_moe_proportion(moe, confidence, p_estimate);
                SendSuccess(res, "ci.sample-size", {
                    {"n", n}, {"type", "proportion"}, {"moe", moe},
                    {"p_estimate", p_estimate}, {"confidence", confidence}
                });
            }
        });
}

}  // namespace routes
}  // namespace statcpp_rest

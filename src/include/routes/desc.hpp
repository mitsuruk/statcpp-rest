/**
 * @file routes/desc.hpp
 * @brief Route registration for the desc category (descriptive statistics)
 *
 * 20 endpoints:
 *   POST /api/desc/summary, mean, median, sd, var, percentile, quartiles,
 *        skewness, kurtosis, gmean, hmean, trimmed-mean, mode, range,
 *        iqr, cv, five-number, freq, se, zscore
 */

#pragma once

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <algorithm>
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

namespace statcpp_rest {
namespace routes {

/**
 * @brief Common routine to extract data array from request
 * @param req httplib::Request
 * @param res httplib::Response
 * @param command Command name
 * @param[out] data Extracted data
 * @return true on success
 */
inline bool ParseDataFromRequest(const httplib::Request& req,
                                 httplib::Response& res,
                                 const std::string& command,
                                 std::vector<double>& data) {
    nlohmann::json j;
    std::string err;

    if (!ParseRequestJson(req.body, j, err)) {
        SendError(res, command, err);
        return false;
    }
    if (!ValidateDataFileExclusive(j, err)) {
        SendError(res, command, err);
        return false;
    }
    if (!ExtractData(j, data, err)) {
        SendError(res, command, err);
        return false;
    }
    return true;
}

/**
 * @brief Register all routes for the desc category
 * @param svr httplib::Server
 */
inline void RegisterDescRoutes(httplib::Server& svr) {
    // POST /api/desc/summary — Summary statistics
    svr.Post("/api/desc/summary",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            if (!ParseDataFromRequest(req, res, "desc.summary", data)) return;

            std::sort(data.begin(), data.end());
            auto fns = statcpp::five_number_summary(data.begin(), data.end());
            double m = statcpp::mean(data.begin(), data.end());
            double sd = statcpp::sample_stddev(data.begin(), data.end());
            double sk = statcpp::skewness(data.begin(), data.end());
            double ku = statcpp::kurtosis(data.begin(), data.end());

            nlohmann::json result = {
                {"n", data.size()},
                {"mean", m},
                {"sd", sd},
                {"min", fns.min},
                {"q1", fns.q1},
                {"median", fns.median},
                {"q3", fns.q3},
                {"max", fns.max},
                {"skewness", sk},
                {"kurtosis", ku}
            };
            SendSuccess(res, "desc.summary", result);
        });

    // POST /api/desc/mean — Mean
    svr.Post("/api/desc/mean",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            if (!ParseDataFromRequest(req, res, "desc.mean", data)) return;

            double val = statcpp::mean(data.begin(), data.end());
            SendSuccess(res, "desc.mean", {{"mean", val}});
        });

    // POST /api/desc/median — Median
    svr.Post("/api/desc/median",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            if (!ParseDataFromRequest(req, res, "desc.median", data)) return;

            std::sort(data.begin(), data.end());
            double val = statcpp::median(data.begin(), data.end());
            SendSuccess(res, "desc.median", {{"median", val}});
        });

    // POST /api/desc/sd — Standard deviation (sample / population)
    svr.Post("/api/desc/sd",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "desc.sd", err); return; }
            if (!ValidateDataFileExclusive(j, err)) { SendError(res, "desc.sd", err); return; }
            if (!ExtractData(j, data, err)) { SendError(res, "desc.sd", err); return; }

            auto opts = ExtractOptions(j);
            bool population = opts.value("population", false);

            double val = population
                ? statcpp::population_stddev(data.begin(), data.end())
                : statcpp::sample_stddev(data.begin(), data.end());
            SendSuccess(res, "desc.sd", {{"sd", val}, {"population", population}});
        });

    // POST /api/desc/var — Variance (sample / population)
    svr.Post("/api/desc/var",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "desc.var", err); return; }
            if (!ValidateDataFileExclusive(j, err)) { SendError(res, "desc.var", err); return; }
            if (!ExtractData(j, data, err)) { SendError(res, "desc.var", err); return; }

            auto opts = ExtractOptions(j);
            bool population = opts.value("population", false);

            double val = population
                ? statcpp::population_variance(data.begin(), data.end())
                : statcpp::sample_variance(data.begin(), data.end());
            SendSuccess(res, "desc.var", {{"var", val}, {"population", population}});
        });

    // POST /api/desc/percentile — Percentile (options.p)
    svr.Post("/api/desc/percentile",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "desc.percentile", err); return; }
            if (!ValidateDataFileExclusive(j, err)) { SendError(res, "desc.percentile", err); return; }
            if (!ExtractData(j, data, err)) { SendError(res, "desc.percentile", err); return; }

            auto opts = ExtractOptions(j);
            if (!opts.contains("p") || !opts["p"].is_number()) {
                SendError(res, "desc.percentile", "options.p is required (0.0 to 1.0)");
                return;
            }
            double p = opts["p"].get<double>();
            if (p < 0.0 || p > 1.0) {
                SendError(res, "desc.percentile", "options.p must be between 0.0 and 1.0");
                return;
            }

            std::sort(data.begin(), data.end());
            double val = statcpp::percentile(data.begin(), data.end(), p);
            SendSuccess(res, "desc.percentile", {{"percentile", val}, {"p", p}});
        });

    // POST /api/desc/quartiles — Quartiles
    svr.Post("/api/desc/quartiles",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            if (!ParseDataFromRequest(req, res, "desc.quartiles", data)) return;

            std::sort(data.begin(), data.end());
            auto q = statcpp::quartiles(data.begin(), data.end());
            SendSuccess(res, "desc.quartiles", {{"q1", q.q1}, {"q2", q.q2}, {"q3", q.q3}});
        });

    // POST /api/desc/skewness — Skewness
    svr.Post("/api/desc/skewness",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            if (!ParseDataFromRequest(req, res, "desc.skewness", data)) return;

            double val = statcpp::skewness(data.begin(), data.end());
            SendSuccess(res, "desc.skewness", {{"skewness", val}});
        });

    // POST /api/desc/kurtosis — Kurtosis
    svr.Post("/api/desc/kurtosis",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            if (!ParseDataFromRequest(req, res, "desc.kurtosis", data)) return;

            double val = statcpp::kurtosis(data.begin(), data.end());
            SendSuccess(res, "desc.kurtosis", {{"kurtosis", val}});
        });

    // POST /api/desc/gmean — Geometric mean
    svr.Post("/api/desc/gmean",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            if (!ParseDataFromRequest(req, res, "desc.gmean", data)) return;

            double val = statcpp::geometric_mean(data.begin(), data.end());
            SendSuccess(res, "desc.gmean", {{"gmean", val}});
        });

    // POST /api/desc/hmean — Harmonic mean
    svr.Post("/api/desc/hmean",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            if (!ParseDataFromRequest(req, res, "desc.hmean", data)) return;

            double val = statcpp::harmonic_mean(data.begin(), data.end());
            SendSuccess(res, "desc.hmean", {{"hmean", val}});
        });

    // POST /api/desc/trimmed-mean — Trimmed mean (options.trim)
    svr.Post("/api/desc/trimmed-mean",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "desc.trimmed-mean", err); return; }
            if (!ValidateDataFileExclusive(j, err)) { SendError(res, "desc.trimmed-mean", err); return; }
            if (!ExtractData(j, data, err)) { SendError(res, "desc.trimmed-mean", err); return; }

            auto opts = ExtractOptions(j);
            double trim = opts.value("trim", 0.1);
            if (trim < 0.0 || trim >= 0.5) {
                SendError(res, "desc.trimmed-mean", "options.trim must be in [0.0, 0.5)");
                return;
            }

            std::sort(data.begin(), data.end());
            double val = statcpp::trimmed_mean(data.begin(), data.end(), trim);
            SendSuccess(res, "desc.trimmed-mean", {{"trimmed_mean", val}, {"trim", trim}});
        });

    // POST /api/desc/mode — Mode
    svr.Post("/api/desc/mode",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            if (!ParseDataFromRequest(req, res, "desc.mode", data)) return;

            auto m = statcpp::modes(data.begin(), data.end());
            SendSuccess(res, "desc.mode", {{"modes", m}});
        });

    // POST /api/desc/range — Range
    svr.Post("/api/desc/range",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            if (!ParseDataFromRequest(req, res, "desc.range", data)) return;

            double val = statcpp::range(data.begin(), data.end());
            SendSuccess(res, "desc.range", {{"range", val}});
        });

    // POST /api/desc/iqr — Interquartile range
    svr.Post("/api/desc/iqr",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            if (!ParseDataFromRequest(req, res, "desc.iqr", data)) return;

            std::sort(data.begin(), data.end());
            double val = statcpp::iqr(data.begin(), data.end());
            SendSuccess(res, "desc.iqr", {{"iqr", val}});
        });

    // POST /api/desc/cv — Coefficient of variation
    svr.Post("/api/desc/cv",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            if (!ParseDataFromRequest(req, res, "desc.cv", data)) return;

            double val = statcpp::coefficient_of_variation(data.begin(), data.end());
            SendSuccess(res, "desc.cv", {{"cv", val}});
        });

    // POST /api/desc/five-number — Five-number summary
    svr.Post("/api/desc/five-number",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            if (!ParseDataFromRequest(req, res, "desc.five-number", data)) return;

            std::sort(data.begin(), data.end());
            auto fns = statcpp::five_number_summary(data.begin(), data.end());
            nlohmann::json result = {
                {"min", fns.min},
                {"q1", fns.q1},
                {"median", fns.median},
                {"q3", fns.q3},
                {"max", fns.max}
            };
            SendSuccess(res, "desc.five-number", result);
        });

    // POST /api/desc/freq — Frequency distribution table
    svr.Post("/api/desc/freq",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            if (!ParseDataFromRequest(req, res, "desc.freq", data)) return;

            auto ft = statcpp::frequency_table(data.begin(), data.end());
            nlohmann::json entries = nlohmann::json::array();
            for (const auto& e : ft.entries) {
                entries.push_back({
                    {"value", e.value},
                    {"count", e.count},
                    {"relative_frequency", e.relative_frequency},
                    {"cumulative_count", e.cumulative_count},
                    {"cumulative_relative_frequency", e.cumulative_relative_frequency}
                });
            }
            nlohmann::json result = {
                {"total_count", ft.total_count},
                {"entries", entries}
            };
            SendSuccess(res, "desc.freq", result);
        });

    // POST /api/desc/se — Standard error
    svr.Post("/api/desc/se",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            if (!ParseDataFromRequest(req, res, "desc.se", data)) return;

            if (data.size() < 2) {
                SendError(res, "desc.se", "need at least 2 elements");
                return;
            }
            double val = statcpp::standard_error(data.begin(), data.end());
            SendSuccess(res, "desc.se", {{"se", val}});
        });

    // POST /api/desc/zscore — Z-score
    svr.Post("/api/desc/zscore",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            if (!ParseDataFromRequest(req, res, "desc.zscore", data)) return;

            if (data.size() < 2) {
                SendError(res, "desc.zscore", "need at least 2 elements");
                return;
            }
            double m = statcpp::mean(data.begin(), data.end());
            double sd = statcpp::sample_stddev(data.begin(), data.end());
            if (sd == 0.0) {
                SendError(res, "desc.zscore", "standard deviation is zero");
                return;
            }

            std::vector<double> zscores;
            zscores.reserve(data.size());
            for (double x : data) {
                zscores.push_back((x - m) / sd);
            }
            SendSuccess(res, "desc.zscore", {{"zscores", zscores}, {"mean", m}, {"sd", sd}});
        });
}

}  // namespace routes
}  // namespace statcpp_rest

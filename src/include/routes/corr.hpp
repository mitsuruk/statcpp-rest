/**
 * @file routes/corr.hpp
 * @brief Route registration for the corr category (correlation and covariance)
 *
 * 4 endpoints:
 *   POST /api/corr/pearson, spearman, kendall, cov
 */

#pragma once

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <string>
#include <vector>

#include <statcpp/correlation_covariance.hpp>

#include "json_helpers.hpp"

namespace statcpp_rest {
namespace routes {

/**
 * @brief Register all routes for the corr category
 * @param svr httplib::Server
 */
inline void RegisterCorrRoutes(httplib::Server& svr) {

    // POST /api/corr/pearson — Pearson correlation coefficient
    svr.Post("/api/corr/pearson",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "corr.pearson", err); return; }

            std::vector<double> d1, d2;
            if (!ExtractTwoSampleData(j, d1, d2, err)) { SendError(res, "corr.pearson", err); return; }

            double val = statcpp::pearson_correlation(d1.begin(), d1.end(), d2.begin(), d2.end());
            SendSuccess(res, "corr.pearson", {{"pearson", val}});
        });

    // POST /api/corr/spearman — Spearman rank correlation coefficient
    svr.Post("/api/corr/spearman",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "corr.spearman", err); return; }

            std::vector<double> d1, d2;
            if (!ExtractTwoSampleData(j, d1, d2, err)) { SendError(res, "corr.spearman", err); return; }

            double val = statcpp::spearman_correlation(d1.begin(), d1.end(), d2.begin(), d2.end());
            SendSuccess(res, "corr.spearman", {{"spearman", val}});
        });

    // POST /api/corr/kendall — Kendall rank correlation coefficient (tau-b)
    svr.Post("/api/corr/kendall",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "corr.kendall", err); return; }

            std::vector<double> d1, d2;
            if (!ExtractTwoSampleData(j, d1, d2, err)) { SendError(res, "corr.kendall", err); return; }

            double val = statcpp::kendall_tau(d1.begin(), d1.end(), d2.begin(), d2.end());
            SendSuccess(res, "corr.kendall", {{"kendall", val}});
        });

    // POST /api/corr/cov — Covariance (sample / population)
    svr.Post("/api/corr/cov",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "corr.cov", err); return; }

            std::vector<double> d1, d2;
            if (!ExtractTwoSampleData(j, d1, d2, err)) { SendError(res, "corr.cov", err); return; }

            auto opts = ExtractOptions(j);
            bool population = opts.value("population", false);

            double val = population
                ? statcpp::population_covariance(d1.begin(), d1.end(), d2.begin(), d2.end())
                : statcpp::sample_covariance(d1.begin(), d1.end(), d2.begin(), d2.end());
            SendSuccess(res, "corr.cov", {{"cov", val}, {"population", population}});
        });
}

}  // namespace routes
}  // namespace statcpp_rest

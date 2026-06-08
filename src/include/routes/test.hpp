/**
 * @file routes/test.hpp
 * @brief Route registration for the test category (statistical tests)
 *
 * 16 endpoints:
 *   POST /api/test/t, welch, z, z-prop, z-prop2, f,
 *        shapiro, lilliefors, mann-whitney, wilcoxon,
 *        kruskal-wallis, chisq-gof, chisq-independence,
 *        fisher, levene, bartlett
 */

#pragma once

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <cstdint>
#include <string>
#include <vector>

#include <statcpp/nonparametric_tests.hpp>
#include <statcpp/parametric_tests.hpp>

#include "json_helpers.hpp"

namespace statcpp_rest {
namespace routes {

// =========================================================================
// Helper: parsing alternative hypothesis
// =========================================================================

/**
 * @brief Get statcpp::alternative_hypothesis from options.alternative
 * @param opts options JSON
 * @return alternative_hypothesis (default: two_sided)
 */
inline statcpp::alternative_hypothesis ParseAlternative(const nlohmann::json& opts) {
    std::string alt = opts.value("alternative", "two-sided");
    if (alt == "less") return statcpp::alternative_hypothesis::less;
    if (alt == "greater") return statcpp::alternative_hypothesis::greater;
    return statcpp::alternative_hypothesis::two_sided;
}

/**
 * @brief Convert alternative_hypothesis to string
 * @param alt alternative_hypothesis
 * @return String representation
 */
inline std::string AlternativeToString(statcpp::alternative_hypothesis alt) {
    switch (alt) {
        case statcpp::alternative_hypothesis::less:      return "less";
        case statcpp::alternative_hypothesis::greater:   return "greater";
        case statcpp::alternative_hypothesis::two_sided: return "two-sided";
    }
    return "two-sided";
}

/**
 * @brief Convert test_result to JSON
 * @param tr test_result
 * @return JSON object
 */
inline nlohmann::json TestResultToJson(const statcpp::test_result& tr) {
    nlohmann::json result = {
        {"statistic", tr.statistic},
        {"p_value", tr.p_value},
        {"df", tr.df},
        {"alternative", AlternativeToString(tr.alternative)}
    };
    if (!std::isnan(tr.df2)) {
        result["df2"] = tr.df2;
    }
    return result;
}

/**
 * @brief Extract vector<vector<double>> (group data) from JSON array
 * @param j Parsed JSON
 * @param key Key name ("groups" or "table")
 * @param[out] groups Extracted result
 * @param[out] error_msg Error message
 * @return true on success
 */
inline bool ExtractGroups(const nlohmann::json& j,
                          const std::string& key,
                          std::vector<std::vector<double>>& groups,
                          std::string& error_msg) {
    if (!j.contains(key)) {
        error_msg = "missing '" + key + "' field";
        return false;
    }
    const auto& g = j[key];
    if (!g.is_array() || g.empty()) {
        error_msg = "'" + key + "' must be a non-empty array of arrays";
        return false;
    }
    groups.clear();
    for (std::size_t i = 0; i < g.size(); ++i) {
        if (!g[i].is_array()) {
            error_msg = "'" + key + "[" + std::to_string(i) + "]' must be an array";
            return false;
        }
        std::vector<double> row;
        row.reserve(g[i].size());
        for (std::size_t k = 0; k < g[i].size(); ++k) {
            if (!g[i][k].is_number()) {
                error_msg = "'" + key + "[" + std::to_string(i) + "][" + std::to_string(k) + "]' is not a number";
                return false;
            }
            row.push_back(g[i][k].get<double>());
        }
        groups.push_back(std::move(row));
    }
    return true;
}

/**
 * @brief Register all routes for the test category
 * @param svr httplib::Server
 */
inline void RegisterTestRoutes(httplib::Server& svr) {

    // POST /api/test/t — t-test (1-sample, 2-sample, paired)
    svr.Post("/api/test/t",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "test.t", err); return; }

            auto opts = ExtractOptions(j);
            auto alt = ParseAlternative(opts);
            std::string type = opts.value("type", "one-sample");

            if (type == "paired") {
                // Paired t-test
                std::vector<double> d1, d2;
                if (!ExtractTwoSampleData(j, d1, d2, err)) { SendError(res, "test.t", err); return; }
                auto tr = statcpp::t_test_paired(d1.begin(), d1.end(), d2.begin(), d2.end(), alt);
                auto result = TestResultToJson(tr);
                result["type"] = "paired";
                SendSuccess(res, "test.t", result);
            } else if (type == "two-sample") {
                // Two-sample t-test (equal variance assumption)
                std::vector<double> d1, d2;
                if (!ExtractTwoSampleData(j, d1, d2, err)) { SendError(res, "test.t", err); return; }
                auto tr = statcpp::t_test_two_sample(d1.begin(), d1.end(), d2.begin(), d2.end(), alt);
                auto result = TestResultToJson(tr);
                result["type"] = "two-sample";
                SendSuccess(res, "test.t", result);
            } else {
                // One-sample t-test
                std::vector<double> data;
                if (!ExtractData(j, data, err)) { SendError(res, "test.t", err); return; }
                double mu0 = opts.value("mu", 0.0);
                auto tr = statcpp::t_test(data.begin(), data.end(), mu0, alt);
                auto result = TestResultToJson(tr);
                result["type"] = "one-sample";
                result["mu"] = mu0;
                SendSuccess(res, "test.t", result);
            }
        });

    // POST /api/test/welch — Welch's t-test
    svr.Post("/api/test/welch",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "test.welch", err); return; }

            std::vector<double> d1, d2;
            if (!ExtractTwoSampleData(j, d1, d2, err)) { SendError(res, "test.welch", err); return; }

            auto opts = ExtractOptions(j);
            auto alt = ParseAlternative(opts);
            auto tr = statcpp::t_test_welch(d1.begin(), d1.end(), d2.begin(), d2.end(), alt);
            SendSuccess(res, "test.welch", TestResultToJson(tr));
        });

    // POST /api/test/z — Z-test
    svr.Post("/api/test/z",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "test.z", err); return; }

            std::vector<double> data;
            if (!ExtractData(j, data, err)) { SendError(res, "test.z", err); return; }

            auto opts = ExtractOptions(j);
            if (!opts.contains("sigma") || !opts["sigma"].is_number()) {
                SendError(res, "test.z", "options.sigma is required"); return;
            }
            double mu0 = opts.value("mu", 0.0);
            double sigma = opts["sigma"].get<double>();
            auto alt = ParseAlternative(opts);
            auto tr = statcpp::z_test(data.begin(), data.end(), mu0, sigma, alt);
            auto result = TestResultToJson(tr);
            result["mu"] = mu0;
            result["sigma"] = sigma;
            SendSuccess(res, "test.z", result);
        });

    // POST /api/test/z-prop — One-sample proportion z-test
    svr.Post("/api/test/z-prop",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "test.z-prop", err); return; }

            auto opts = ExtractOptions(j);
            if (!j.contains("successes") || !j.contains("trials") || !opts.contains("p0")) {
                SendError(res, "test.z-prop", "requires 'successes', 'trials', and options.p0"); return;
            }
            auto successes = j["successes"].get<std::size_t>();
            auto trials = j["trials"].get<std::size_t>();
            double p0 = opts["p0"].get<double>();
            auto alt = ParseAlternative(opts);
            auto tr = statcpp::z_test_proportion(successes, trials, p0, alt);
            auto result = TestResultToJson(tr);
            result["successes"] = successes;
            result["trials"] = trials;
            result["p0"] = p0;
            SendSuccess(res, "test.z-prop", result);
        });

    // POST /api/test/z-prop2 — Two-sample proportion z-test
    svr.Post("/api/test/z-prop2",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "test.z-prop2", err); return; }

            if (!j.contains("successes1") || !j.contains("trials1") ||
                !j.contains("successes2") || !j.contains("trials2")) {
                SendError(res, "test.z-prop2",
                    "requires 'successes1', 'trials1', 'successes2', 'trials2'"); return;
            }
            auto s1 = j["successes1"].get<std::size_t>();
            auto t1 = j["trials1"].get<std::size_t>();
            auto s2 = j["successes2"].get<std::size_t>();
            auto t2 = j["trials2"].get<std::size_t>();
            auto opts = ExtractOptions(j);
            auto alt = ParseAlternative(opts);
            auto tr = statcpp::z_test_proportion_two_sample(s1, t1, s2, t2, alt);
            SendSuccess(res, "test.z-prop2", TestResultToJson(tr));
        });

    // POST /api/test/f — F-test
    svr.Post("/api/test/f",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "test.f", err); return; }

            std::vector<double> d1, d2;
            if (!ExtractTwoSampleData(j, d1, d2, err)) { SendError(res, "test.f", err); return; }

            auto opts = ExtractOptions(j);
            auto alt = ParseAlternative(opts);
            auto tr = statcpp::f_test(d1.begin(), d1.end(), d2.begin(), d2.end(), alt);
            SendSuccess(res, "test.f", TestResultToJson(tr));
        });

    // POST /api/test/shapiro — Shapiro-Wilk test
    svr.Post("/api/test/shapiro",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "test.shapiro", err); return; }
            if (!ExtractData(j, data, err)) { SendError(res, "test.shapiro", err); return; }

            if (data.size() < 3) {
                SendError(res, "test.shapiro", "need at least 3 elements"); return;
            }
            auto tr = statcpp::shapiro_wilk_test(data.begin(), data.end());
            SendSuccess(res, "test.shapiro", TestResultToJson(tr));
        });

    // POST /api/test/lilliefors — Lilliefors test
    svr.Post("/api/test/lilliefors",
        [](const httplib::Request& req, httplib::Response& res) {
            std::vector<double> data;
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "test.lilliefors", err); return; }
            if (!ExtractData(j, data, err)) { SendError(res, "test.lilliefors", err); return; }

            if (data.size() < 4) {
                SendError(res, "test.lilliefors", "need at least 4 elements"); return;
            }
            auto tr = statcpp::lilliefors_test(data.begin(), data.end());
            SendSuccess(res, "test.lilliefors", TestResultToJson(tr));
        });

    // POST /api/test/mann-whitney — Mann-Whitney U test
    svr.Post("/api/test/mann-whitney",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "test.mann-whitney", err); return; }

            std::vector<double> d1, d2;
            if (!ExtractTwoSampleData(j, d1, d2, err)) { SendError(res, "test.mann-whitney", err); return; }

            auto opts = ExtractOptions(j);
            auto alt = ParseAlternative(opts);
            auto tr = statcpp::mann_whitney_u_test(d1.begin(), d1.end(), d2.begin(), d2.end(), alt);
            SendSuccess(res, "test.mann-whitney", TestResultToJson(tr));
        });

    // POST /api/test/wilcoxon — Wilcoxon signed-rank test
    svr.Post("/api/test/wilcoxon",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "test.wilcoxon", err); return; }

            std::vector<double> data;
            if (!ExtractData(j, data, err)) { SendError(res, "test.wilcoxon", err); return; }

            auto opts = ExtractOptions(j);
            double mu0 = opts.value("mu", 0.0);
            auto alt = ParseAlternative(opts);
            auto tr = statcpp::wilcoxon_signed_rank_test(data.begin(), data.end(), mu0, alt);
            auto result = TestResultToJson(tr);
            result["mu"] = mu0;
            SendSuccess(res, "test.wilcoxon", result);
        });

    // POST /api/test/kruskal-wallis — Kruskal-Wallis test
    svr.Post("/api/test/kruskal-wallis",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "test.kruskal-wallis", err); return; }

            std::vector<std::vector<double>> groups;
            if (!ExtractGroups(j, "groups", groups, err)) {
                SendError(res, "test.kruskal-wallis", err); return;
            }
            if (groups.size() < 2) {
                SendError(res, "test.kruskal-wallis", "need at least 2 groups"); return;
            }
            auto tr = statcpp::kruskal_wallis_test(groups);
            SendSuccess(res, "test.kruskal-wallis", TestResultToJson(tr));
        });

    // POST /api/test/chisq-gof — Chi-squared goodness-of-fit test
    svr.Post("/api/test/chisq-gof",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "test.chisq-gof", err); return; }

            if (!j.contains("observed") || !j["observed"].is_array()) {
                SendError(res, "test.chisq-gof", "missing 'observed' array"); return;
            }
            std::vector<double> observed;
            for (const auto& v : j["observed"]) {
                if (!v.is_number()) { SendError(res, "test.chisq-gof", "observed values must be numbers"); return; }
                observed.push_back(v.get<double>());
            }

            if (j.contains("expected") && j["expected"].is_array()) {
                // Expected values specified
                std::vector<double> expected;
                for (const auto& v : j["expected"]) {
                    if (!v.is_number()) { SendError(res, "test.chisq-gof", "expected values must be numbers"); return; }
                    expected.push_back(v.get<double>());
                }
                if (observed.size() != expected.size()) {
                    SendError(res, "test.chisq-gof", "observed and expected must have same length"); return;
                }
                auto tr = statcpp::chisq_test_gof(observed.begin(), observed.end(),
                                                   expected.begin(), expected.end());
                SendSuccess(res, "test.chisq-gof", TestResultToJson(tr));
            } else {
                // Uniform distribution assumption
                auto tr = statcpp::chisq_test_gof_uniform(observed.begin(), observed.end());
                SendSuccess(res, "test.chisq-gof", TestResultToJson(tr));
            }
        });

    // POST /api/test/chisq-independence — Chi-squared test of independence
    svr.Post("/api/test/chisq-independence",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "test.chisq-independence", err); return; }

            std::vector<std::vector<double>> table;
            if (!ExtractGroups(j, "table", table, err)) {
                SendError(res, "test.chisq-independence", err); return;
            }
            if (table.size() < 2) {
                SendError(res, "test.chisq-independence", "table must have at least 2 rows"); return;
            }
            auto tr = statcpp::chisq_test_independence(table);
            SendSuccess(res, "test.chisq-independence", TestResultToJson(tr));
        });

    // POST /api/test/fisher — Fisher's exact test
    svr.Post("/api/test/fisher",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "test.fisher", err); return; }

            // 2x2 table: [[a, b], [c, d]] or individual a, b, c, d fields
            std::uint64_t a, b, c, d;
            if (j.contains("table") && j["table"].is_array() && j["table"].size() == 2) {
                auto& row0 = j["table"][0];
                auto& row1 = j["table"][1];
                if (!row0.is_array() || row0.size() != 2 || !row1.is_array() || row1.size() != 2) {
                    SendError(res, "test.fisher", "table must be [[a,b],[c,d]]"); return;
                }
                a = row0[0].get<std::uint64_t>();
                b = row0[1].get<std::uint64_t>();
                c = row1[0].get<std::uint64_t>();
                d = row1[1].get<std::uint64_t>();
            } else if (j.contains("a") && j.contains("b") && j.contains("c") && j.contains("d")) {
                a = j["a"].get<std::uint64_t>();
                b = j["b"].get<std::uint64_t>();
                c = j["c"].get<std::uint64_t>();
                d = j["d"].get<std::uint64_t>();
            } else {
                SendError(res, "test.fisher",
                    "requires 'table': [[a,b],[c,d]] or individual 'a','b','c','d' fields"); return;
            }

            auto opts = ExtractOptions(j);
            auto alt = ParseAlternative(opts);
            auto tr = statcpp::fisher_exact_test(a, b, c, d, alt);
            SendSuccess(res, "test.fisher", TestResultToJson(tr));
        });

    // POST /api/test/levene — Levene's test
    svr.Post("/api/test/levene",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "test.levene", err); return; }

            std::vector<std::vector<double>> groups;
            if (!ExtractGroups(j, "groups", groups, err)) {
                SendError(res, "test.levene", err); return;
            }
            if (groups.size() < 2) {
                SendError(res, "test.levene", "need at least 2 groups"); return;
            }
            auto tr = statcpp::levene_test(groups);
            SendSuccess(res, "test.levene", TestResultToJson(tr));
        });

    // POST /api/test/bartlett — Bartlett's test
    svr.Post("/api/test/bartlett",
        [](const httplib::Request& req, httplib::Response& res) {
            nlohmann::json j;
            std::string err;
            if (!ParseRequestJson(req.body, j, err)) { SendError(res, "test.bartlett", err); return; }

            std::vector<std::vector<double>> groups;
            if (!ExtractGroups(j, "groups", groups, err)) {
                SendError(res, "test.bartlett", err); return;
            }
            if (groups.size() < 2) {
                SendError(res, "test.bartlett", "need at least 2 groups"); return;
            }
            auto tr = statcpp::bartlett_test(groups);
            SendSuccess(res, "test.bartlett", TestResultToJson(tr));
        });
}

}  // namespace routes
}  // namespace statcpp_rest

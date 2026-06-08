/**
 * @file main.cpp
 * @brief Entry point for the statcpp-rest server
 *
 * REST API server using cpp-httplib.
 * Startup options:
 *   --port PORT   Listening port (default: 8080)
 *   --verbose     Development logging (outputs Debug/Warning to stderr)
 */

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <exception>
#include <string>

#include "json_helpers.hpp"
#include "routes/anova.hpp"
#include "routes/ci.hpp"
#include "routes/corr.hpp"
#include "routes/desc.hpp"
#include "routes/effect.hpp"
#include "routes/multiple.hpp"
#include "routes/reg.hpp"
#include "routes/test.hpp"
#include "server_config.hpp"
#include "server_logger.hpp"

/// @brief API version string
constexpr const char* kApiVersion = "0.1.0";

/**
 * @brief Register utility routes
 * @param svr httplib::Server instance
 *
 * GET /        — API info (version, endpoint list)
 * GET /health  — Health check
 * GET /stop    — Stop server (for development)
 */
void SetupUtilityRoutes(httplib::Server& svr) {
    // GET / — API info
    svr.Get("/", [](const httplib::Request& /*req*/, httplib::Response& res) {
        nlohmann::json j = {
            {"name", "statcpp-rest"},
            {"version", kApiVersion},
            {"endpoints", {
                "GET  /",
                "GET  /health",
                "GET  /stop"
            }}
        };
        res.set_content(j.dump(2), "application/json");
    });

    // GET /health — Health check
    svr.Get("/health", [](const httplib::Request& /*req*/, httplib::Response& res) {
        nlohmann::json j = {
            {"status", "ok"}
        };
        res.set_content(j.dump(), "application/json");
    });

    // GET /stop — Stop server (for development)
    svr.Get("/stop", [&svr](const httplib::Request& /*req*/, httplib::Response& res) {
        nlohmann::json j = {
            {"message", "Server is shutting down..."}
        };
        res.set_content(j.dump(), "application/json");
        svr.stop();
    });
}

/**
 * @brief Entry point
 * @param argc Number of arguments
 * @param argv Array of arguments
 * @return Exit code (0: success, 1: error)
 */
int main(int argc, char* argv[]) {
    // Parse startup options
    auto config = statcpp_rest::ServerConfig::Parse(argc, argv);

    // Initialize logger
    statcpp_rest::LogConfig log_config;
    log_config.verbose = config.verbose;
    statcpp_rest::ServerLogger logger(log_config);

    httplib::Server svr;

    // Request body size limit (10MB)
    svr.set_payload_max_length(statcpp_rest::kMaxRequestBodySize);

    // Exception handler: convert exceptions thrown by statcpp into JSON error responses
    svr.set_exception_handler(
        [](const httplib::Request& /*req*/, httplib::Response& res,
           std::exception_ptr ep) {
            std::string msg = "internal server error";
            try {
                std::rethrow_exception(ep);
            } catch (const std::exception& e) {
                msg = e.what();
            } catch (...) {
                // Unknown exception
            }
            nlohmann::json j = {
                {"status", "error"},
                {"error", msg}
            };
            res.set_content(j.dump(), "application/json");
            res.status = 400;
        });

    // Connect logger to cpp-httplib
    svr.set_pre_routing_handler(
        logger.MakePreRoutingHandler<httplib::Request, httplib::Response,
                                     httplib::Server::HandlerResponse>());
    svr.set_logger(
        logger.MakeRequestLogger<httplib::Request, httplib::Response>());

    // Register routes
    SetupUtilityRoutes(svr);
    statcpp_rest::routes::RegisterDescRoutes(svr);
    statcpp_rest::routes::RegisterTestRoutes(svr);
    statcpp_rest::routes::RegisterCorrRoutes(svr);
    statcpp_rest::routes::RegisterCiRoutes(svr);
    statcpp_rest::routes::RegisterEffectRoutes(svr);
    statcpp_rest::routes::RegisterRegRoutes(svr);
    statcpp_rest::routes::RegisterAnovaRoutes(svr);
    statcpp_rest::routes::RegisterMultipleRoutes(svr);

    // Startup message
    logger.Log(statcpp_rest::LogLevel::Info,
               std::string("statcpp-rest v") + kApiVersion);
    logger.Log(statcpp_rest::LogLevel::Info,
               "Listening on http://" + config.host + ":"
               + std::to_string(config.port));

    // Start server (blocking)
    if (!svr.listen(config.host, config.port)) {
        logger.Log(statcpp_rest::LogLevel::Error,
                   "Failed to start server on " + config.host + ":"
                   + std::to_string(config.port));
        return 1;
    }

    logger.Log(statcpp_rest::LogLevel::Info, "Server stopped.");
    return 0;
}

/**
 * @file server_logger.hpp
 * @brief Server logger (header-only, non-Singleton, thread-safe)
 *
 * Log levels (4 levels):
 *   Debug   -- Request details, processing time (stderr only in verbose mode)
 *   Info    -- Startup/shutdown, port number (always stderr)
 *   Warning -- Slow queries (>1s), HTTP 4xx (stderr only in verbose mode)
 *   Error   -- Internal errors, exceptions (always stderr)
 *
 * Integration with cpp-httplib:
 *   MakeRequestLogger()    -> svr.set_logger()
 *   MakeErrorLogger()      -> svr.set_error_handler()
 *   MakePreRoutingHandler() -> svr.set_pre_routing_handler()
 */

#pragma once

#include <chrono>
#include <cstdio>
#include <ctime>
#include <functional>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>

namespace statcpp_rest {

/// @brief Log level
enum class LogLevel {
    Debug,    ///< Request details, processing time
    Info,     ///< Startup/shutdown, port number
    Warning,  ///< Slow queries, HTTP 4xx
    Error     ///< Internal errors, exceptions
};

/// @brief Log configuration
struct LogConfig {
    bool verbose = false;  ///< Whether to output Debug/Warning to stderr
};

/// @brief Key for storing the start time in pre_routing_handler
constexpr const char* kStartTimeKey = "__start_time_us";

/// @brief Slow query threshold (milliseconds)
constexpr long long kSlowRequestThresholdMs = 1000;

/**
 * @brief Server logger class
 *
 * Non-Singleton, managed on the stack.
 * Thread-safe via internal mutex.
 */
class ServerLogger {
public:
    /**
     * @brief Constructor
     * @param config Log configuration
     */
    explicit ServerLogger(const LogConfig& config)
        : config_(config) {}

    /**
     * @brief Output a log message
     * @param level Log level
     * @param message Message
     *
     * Output rules:
     *   - Debug:   stderr only in verbose mode
     *   - Info:    always stderr
     *   - Warning: stderr only in verbose mode
     *   - Error:   always stderr
     */
    void Log(LogLevel level, const std::string& message) {
        // Determine whether to write to stderr
        bool write_stderr = false;
        switch (level) {
            case LogLevel::Debug:
                write_stderr = config_.verbose;
                break;
            case LogLevel::Info:
            case LogLevel::Error:
                write_stderr = true;
                break;
            case LogLevel::Warning:
                write_stderr = config_.verbose;
                break;
        }

        if (write_stderr) {
            WriteToStderr(level, message);
        }
    }

    /**
     * @brief Generate a callback for cpp-httplib's set_logger()
     * @return Logger callback (takes Request and Response)
     *
     * Called after request completion. Calculates processing time and outputs the log.
     * Output only in verbose mode (Debug level).
     * Slow queries (>1s) are output at Warning level.
     */
    template <typename Request, typename Response>
    std::function<void(const Request&, const Response&)> MakeRequestLogger() {
        return [this](const Request& req, const Response& res) {
            // Calculate processing time
            std::string duration_str;
            auto it = res.user_data.find(kStartTimeKey);
            long long elapsed_ms = 0;
            if (it != res.user_data.end()) {
                auto start_us = std::any_cast<long long>(it->second);
                auto now_us = std::chrono::duration_cast<std::chrono::microseconds>(
                    std::chrono::steady_clock::now().time_since_epoch()
                ).count();
                elapsed_ms = (now_us - start_us) / 1000;
                duration_str = " (" + std::to_string(elapsed_ms) + "ms)";
            }

            std::string msg = req.method + " " + req.path
                            + " -> " + std::to_string(res.status)
                            + duration_str;

            // Slow query check
            if (elapsed_ms >= kSlowRequestThresholdMs) {
                Log(LogLevel::Warning, "Slow request: " + msg);
            } else {
                Log(LogLevel::Debug, msg);
            }
        };
    }

    /**
     * @brief Generate a callback for cpp-httplib's set_pre_routing_handler()
     * @return HandlerWithResponse callback
     *
     * Records the request start time in Response::user_data.
     * Returns HandlerResponse::Unhandled to proceed with normal routing.
     */
    template <typename Request, typename Response, typename HandlerResponse>
    std::function<HandlerResponse(const Request&, Response&)> MakePreRoutingHandler() {
        return [](const Request& /*req*/, Response& res) -> HandlerResponse {
            long long now_us = std::chrono::duration_cast<std::chrono::microseconds>(
                std::chrono::steady_clock::now().time_since_epoch()
            ).count();
            res.user_data[kStartTimeKey] = now_us;
            return HandlerResponse::Unhandled;
        };
    }

private:
    LogConfig config_;  ///< Log configuration
    std::mutex mutex_;  ///< Mutex for thread safety

    /**
     * @brief Return the string representation of a log level
     * @param level Log level
     * @return Level name (e.g., "INFO", "DEBUG")
     */
    static const char* LevelString(LogLevel level) {
        switch (level) {
            case LogLevel::Debug:   return "DEBUG";
            case LogLevel::Info:    return "INFO";
            case LogLevel::Warning: return "WARN";
            case LogLevel::Error:   return "ERROR";
        }
        return "UNKNOWN";
    }

    /**
     * @brief Return the current timestamp as a string
     * @return "YYYY-MM-DD HH:MM:SS" format
     */
    static std::string Timestamp() {
        auto now = std::chrono::system_clock::now();
        auto time_t_now = std::chrono::system_clock::to_time_t(now);
        std::tm tm_buf{};
        localtime_r(&time_t_now, &tm_buf);

        char buf[20];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm_buf);
        return buf;
    }

    /**
     * @brief Write a log entry to stderr
     * @param level Log level
     * @param message Message
     */
    void WriteToStderr(LogLevel level, const std::string& message) {
        std::lock_guard<std::mutex> lock(mutex_);
        std::cerr << "[" << Timestamp() << "] "
                  << "[" << LevelString(level) << "] "
                  << message << std::endl;
    }
};

}  // namespace statcpp_rest

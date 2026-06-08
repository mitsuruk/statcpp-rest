/**
 * @file json_helpers.hpp
 * @brief Helper functions for JSON request/response handling
 *
 * Provides common JSON parsing, validation, and response construction for the REST API.
 *
 * Request formats:
 *   - Pass data (numeric array) directly
 *   - Pass data1 / data2 (two-sample data)
 *   - Specify a server-local CSV file via file + col
 *   - data and file are mutually exclusive (error if both are specified)
 *
 * Response formats:
 *   Success: {"status": "ok", "command": "desc.mean", "result": {...}}
 *   Failure: {"status": "error", "command": "desc.mean", "error": "..."}
 */

#pragma once

#include <nlohmann/json.hpp>

#include <string>
#include <vector>

namespace statcpp_rest {

/// @brief Maximum request body size (10MB)
constexpr std::size_t kMaxRequestBodySize = 10 * 1024 * 1024;

/**
 * @brief Parse the request body as JSON
 * @param body Request body string
 * @param[out] j Parse result
 * @param[out] error_msg Error message on failure
 * @return true if parsing succeeds
 */
inline bool ParseRequestJson(const std::string& body,
                             nlohmann::json& j,
                             std::string& error_msg) {
    if (body.empty()) {
        error_msg = "request body is empty";
        return false;
    }
    try {
        j = nlohmann::json::parse(body);
    } catch (const nlohmann::json::parse_error& e) {
        error_msg = std::string("invalid JSON: ") + e.what();
        return false;
    }
    if (!j.is_object()) {
        error_msg = "request body must be a JSON object";
        return false;
    }
    return true;
}

/**
 * @brief Extract the numeric array "data" from JSON
 * @param j Parsed JSON
 * @param[out] data Extracted numeric array
 * @param[out] error_msg Error message on failure
 * @return true if extraction succeeds
 */
inline bool ExtractData(const nlohmann::json& j,
                        std::vector<double>& data,
                        std::string& error_msg) {
    if (!j.contains("data")) {
        error_msg = "missing 'data' field";
        return false;
    }
    const auto& d = j["data"];
    if (!d.is_array()) {
        error_msg = "'data' must be an array";
        return false;
    }
    if (d.empty()) {
        error_msg = "'data' array is empty";
        return false;
    }
    data.clear();
    data.reserve(d.size());
    for (std::size_t i = 0; i < d.size(); ++i) {
        if (!d[i].is_number()) {
            error_msg = "'data[" + std::to_string(i) + "]' is not a number";
            return false;
        }
        data.push_back(d[i].get<double>());
    }
    return true;
}

/**
 * @brief Extract two-sample data "data1" / "data2" from JSON
 * @param j Parsed JSON
 * @param[out] data1 First sample data
 * @param[out] data2 Second sample data
 * @param[out] error_msg Error message on failure
 * @return true if extraction succeeds
 */
inline bool ExtractTwoSampleData(const nlohmann::json& j,
                                 std::vector<double>& data1,
                                 std::vector<double>& data2,
                                 std::string& error_msg) {
    if (!j.contains("data1") || !j.contains("data2")) {
        error_msg = "missing 'data1' and/or 'data2' fields";
        return false;
    }
    const auto& d1 = j["data1"];
    const auto& d2 = j["data2"];
    if (!d1.is_array() || !d2.is_array()) {
        error_msg = "'data1' and 'data2' must be arrays";
        return false;
    }
    if (d1.empty() || d2.empty()) {
        error_msg = "'data1' and 'data2' must not be empty";
        return false;
    }
    data1.clear();
    data2.clear();
    data1.reserve(d1.size());
    data2.reserve(d2.size());
    for (std::size_t i = 0; i < d1.size(); ++i) {
        if (!d1[i].is_number()) {
            error_msg = "'data1[" + std::to_string(i) + "]' is not a number";
            return false;
        }
        data1.push_back(d1[i].get<double>());
    }
    for (std::size_t i = 0; i < d2.size(); ++i) {
        if (!d2[i].is_number()) {
            error_msg = "'data2[" + std::to_string(i) + "]' is not a number";
            return false;
        }
        data2.push_back(d2[i].get<double>());
    }
    return true;
}

/**
 * @brief Extract the options object from JSON
 * @param j Parsed JSON
 * @return options object (empty object if not present)
 *
 * options is an optional field, so an empty JSON object is returned if it does not exist.
 */
inline nlohmann::json ExtractOptions(const nlohmann::json& j) {
    if (j.contains("options") && j["options"].is_object()) {
        return j["options"];
    }
    return nlohmann::json::object();
}

/**
 * @brief Check mutual exclusivity of data and file
 * @param j Parsed JSON
 * @param[out] error_msg Error message on failure
 * @return false if both data and file are specified simultaneously
 */
inline bool ValidateDataFileExclusive(const nlohmann::json& j,
                                      std::string& error_msg) {
    bool has_data = j.contains("data") || j.contains("data1");
    bool has_file = j.contains("file");
    if (has_data && has_file) {
        error_msg = "'data'/'data1' and 'file' are mutually exclusive";
        return false;
    }
    return true;
}

/**
 * @brief Build a success response JSON
 * @param command Command name (e.g., "desc.mean")
 * @param result Result object
 * @return Success response JSON
 */
inline nlohmann::json MakeSuccessResponse(const std::string& command,
                                          const nlohmann::json& result) {
    return {
        {"status", "ok"},
        {"command", command},
        {"result", result}
    };
}

/**
 * @brief Build an error response JSON
 * @param command Command name (e.g., "desc.mean")
 * @param error Error message
 * @return Error response JSON
 */
inline nlohmann::json MakeErrorResponse(const std::string& command,
                                        const std::string& error) {
    return {
        {"status", "error"},
        {"command", command},
        {"error", error}
    };
}

/**
 * @brief Send an error response with HTTP 400 (helper)
 * @param res httplib::Response
 * @param command Command name
 * @param error Error message
 *
 * Uses a template parameter to avoid including httplib.h directly.
 */
template <typename Response>
void SendError(Response& res, const std::string& command,
               const std::string& error) {
    res.status = 400;
    res.set_content(MakeErrorResponse(command, error).dump(),
                    "application/json");
}

/**
 * @brief Send a success response with HTTP 200 (helper)
 * @param res httplib::Response
 * @param command Command name
 * @param result Result object
 */
template <typename Response>
void SendSuccess(Response& res, const std::string& command,
                 const nlohmann::json& result) {
    res.set_content(MakeSuccessResponse(command, result).dump(2),
                    "application/json");
}

}  // namespace statcpp_rest

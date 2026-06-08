/**
 * @file server_config.hpp
 * @brief Server configuration and startup option parsing
 *
 * Manually parses argv to extract the following options:
 *   --port PORT   Listening port (default: 8080)
 *   --verbose     Development logging (output Debug/Warning to stderr)
 */

#pragma once

#include <cstdlib>
#include <iostream>
#include <string>

namespace statcpp_rest {

/**
 * @brief Struct that holds server configuration
 */
struct ServerConfig {
    /// Listening host (fixed to localhost)
    std::string host = "127.0.0.1";

    /// Listening port
    int port = 8080;

    /// Development logging (output Debug/Warning to stderr)
    bool verbose = false;

    /**
     * @brief Parse options from argv
     * @param argc Number of arguments
     * @param argv Array of arguments
     * @return true if parsing succeeds, false on error
     *
     * Outputs an error message and returns false if an unrecognized option is encountered.
     */
    static ServerConfig Parse(int argc, char* argv[]) {
        ServerConfig config;

        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];

            if (arg == "--port") {
                if (i + 1 >= argc) {
                    std::cerr << "Error: --port requires a value" << std::endl;
                    std::exit(1);
                }
                ++i;
                char* end = nullptr;
                long val = std::strtol(argv[i], &end, 10);
                if (*end != '\0' || val <= 0 || val > 65535) {
                    std::cerr << "Error: invalid port number: " << argv[i] << std::endl;
                    std::exit(1);
                }
                config.port = static_cast<int>(val);
            } else if (arg == "--verbose") {
                config.verbose = true;
            } else if (arg == "--help" || arg == "-h") {
                std::cerr << "Usage: statcpp-rest [--port PORT] [--verbose]" << std::endl;
                std::cerr << std::endl;
                std::cerr << "Options:" << std::endl;
                std::cerr << "  --port PORT  Listening port (default: 8080)" << std::endl;
                std::cerr << "  --verbose    Enable debug/warning output to stderr" << std::endl;
                std::cerr << "  --help, -h   Show this help message" << std::endl;
                std::exit(0);
            } else {
                std::cerr << "Error: unknown option: " << arg << std::endl;
                std::cerr << "Run with --help for usage." << std::endl;
                std::exit(1);
            }
        }

        return config;
    }
};

}  // namespace statcpp_rest

# cpp-httplib.cmake Reference

## Overview

`cpp-httplib.cmake` is a CMake configuration file that automatically downloads and configures the cpp-httplib library.
It uses CMake's `file(DOWNLOAD)` to fetch the full repository archive from GitHub, with caching in the `download/` directory to avoid redundant downloads.

cpp-httplib is a C++11 single-file header-only cross-platform HTTP/HTTPS library. It provides both client and server functionality in a single header file, making it easy to build REST APIs and web services.

Since cpp-httplib is header-only, no compilation or linking of the library itself is required. Only the include path and pthread linkage need to be configured.

## File Information

| Item | Details |
| ---- | ------- |
| Install Directory | `${CMAKE_CURRENT_SOURCE_DIR}/download/cpp-httplib/cpp-httplib-install` |
| Download URL | https://github.com/yhirose/cpp-httplib/archive/refs/tags/v0.35.0.tar.gz |
| Version | 0.35.0 |
| License | MIT License |

---

## Include Guard

```cmake
include_guard(GLOBAL)
```

This file uses `include_guard(GLOBAL)` to ensure it is only executed once, even if included multiple times.

**Why it's needed:**

- Prevents duplicate `file(DOWNLOAD)` invocations during configure
- Prevents duplicate `target_include_directories` and `target_link_libraries` calls

---

## Directory Structure

```
cpp-httplib/
├── cmake/
│   ├── cpp-httplib.cmake       # This configuration file
│   └── cpp-httplibCmake.md     # This document
├── download/cpp-httplib/
│   ├── v0.35.0.tar.gz          # Cached archive
│   ├── cpp-httplib-0.35.0/     # Extracted repository
│   │   ├── httplib.h           # Main header file
│   │   ├── CMakeLists.txt      # Library's own CMake config
│   │   ├── README.md
│   │   ├── LICENSE
│   │   ├── example/            # Example code
│   │   └── test/               # Test code
│   └── cpp-httplib-install/    # Installed header
│       └── include/
│           └── httplib.h       # The header used by the project
├── src/
│   └── main.cpp
├── build/
└── CMakeLists.txt
```

## Usage

### Adding to CMakeLists.txt

```cmake
include("./cmake/cpp-httplib.cmake")
```

### Build

```bash
mkdir build && cd build
cmake ..
make
```

---

## Processing Flow

### 1. Setting the Directory Paths

```cmake
set(CPP_HTTPLIB_DOWNLOAD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/download/cpp-httplib)
set(CPP_HTTPLIB_INSTALL_DIR ${CPP_HTTPLIB_DOWNLOAD_DIR}/cpp-httplib-install)
set(CPP_HTTPLIB_VERSION "0.35.0")
set(CPP_HTTPLIB_ARCHIVE_URL "https://github.com/yhirose/cpp-httplib/archive/refs/tags/v${CPP_HTTPLIB_VERSION}.tar.gz")
```

### 2. Cache Check and Conditional Download

```cmake
if(EXISTS ${CPP_HTTPLIB_INSTALL_DIR}/include/httplib.h)
    message(STATUS "cpp-httplib already installed")
else()
    # Download, extract, and install ...
endif()
```

The cache logic works as follows:

| Condition | Action |
| --------- | ------ |
| `cpp-httplib-install/include/httplib.h` exists | Skip everything (use cached) |
| `v0.35.0.tar.gz` exists (install missing) | Skip download, extract and install |
| Nothing exists | Download from GitHub, extract and install |

### 3. Download (if needed)

```cmake
file(DOWNLOAD
    ${CPP_HTTPLIB_ARCHIVE_URL}
    ${CPP_HTTPLIB_ARCHIVE}
    SHOW_PROGRESS
    TIMEOUT 120
    INACTIVITY_TIMEOUT 30
    STATUS DOWNLOAD_STATUS
)
```

- Downloads the full repository archive from GitHub as a tar.gz file
- The archive contains the complete repository including examples and tests

### 4. Extract

```cmake
execute_process(
    COMMAND ${CMAKE_COMMAND} -E tar xzf ${CPP_HTTPLIB_ARCHIVE}
    WORKING_DIRECTORY ${CPP_HTTPLIB_DOWNLOAD_DIR}
)
```

- Extracts the archive to `cpp-httplib-0.35.0/` directory
- Uses CMake's built-in tar command for cross-platform compatibility

### 5. Install

```cmake
file(COPY ${CPP_HTTPLIB_EXTRACTED_DIR}/httplib.h
    DESTINATION ${CPP_HTTPLIB_INSTALL_DIR}/include
)
```

- Copies `httplib.h` into `include/` to match the standard `#include <httplib.h>` path
- No compilation step is needed (header-only library)

### 6. Configuring Include Path and Linking

```cmake
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CPP_HTTPLIB_INSTALL_DIR}/include
)

find_package(Threads REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE Threads::Threads)
```

Unlike nlohmann/json, cpp-httplib uses threads internally. On Linux with GCC/g++, explicit pthread linkage is required. On macOS with Apple Clang, pthread is linked by default. The `Threads::Threads` target is used for cross-platform compatibility.

---

## cpp-httplib Library

cpp-httplib consists of a single header file:

| File | Size | Description |
| ---- | ---- | ----------- |
| `httplib.h` | ~1MB | Single-header library containing all HTTP client/server functionality |

---

## Key Features of cpp-httplib

| Feature | Description |
| ------- | ----------- |
| HTTP Server | Multi-threaded HTTP server with routing support |
| HTTP Client | HTTP client with connection keep-alive |
| Routing | Path parameter matching (e.g., `/users/:id`) |
| Static Files | Built-in static file serving |
| Multipart | Multipart form data support for file uploads |
| Compression | gzip/deflate compression (optional, requires zlib) |
| SSL/TLS | HTTPS support (optional, requires OpenSSL/mbedTLS/wolfSSL) |
| Regex Routing | Regular expression-based URL routing |
| Streaming | Chunked transfer encoding and streaming responses |
| Thread Pool | Built-in thread pool for request handling |
| Logger | Request/response logging callback |
| Error Handler | Custom error handler callback |

---

## Usage Examples in C++

### Basic HTTP Server

```cpp
#include <httplib.h>

int main() {
    httplib::Server svr;

    svr.Get("/", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("Hello, World!", "text/plain");
    });

    svr.listen("0.0.0.0", 8080);
    return 0;
}
```

### Path Parameters

```cpp
#include <httplib.h>

int main() {
    httplib::Server svr;

    svr.Get("/users/:id", [](const httplib::Request& req, httplib::Response& res) {
        auto id = req.path_params.at("id");
        res.set_content("User ID: " + id, "text/plain");
    });

    svr.listen("0.0.0.0", 8080);
    return 0;
}
```

### JSON Response (with nlohmann/json)

```cpp
#include <httplib.h>
#include <nlohmann/json.hpp>

int main() {
    httplib::Server svr;

    svr.Get("/api/info", [](const httplib::Request&, httplib::Response& res) {
        nlohmann::json j = {
            {"status", "ok"},
            {"version", "1.0.0"}
        };
        res.set_content(j.dump(), "application/json");
    });

    svr.listen("0.0.0.0", 8080);
    return 0;
}
```

### POST with JSON Body

```cpp
#include <httplib.h>
#include <nlohmann/json.hpp>
#include <iostream>

int main() {
    httplib::Server svr;

    svr.Post("/api/echo", [](const httplib::Request& req, httplib::Response& res) {
        auto j = nlohmann::json::parse(req.body);
        j["echoed"] = true;
        res.set_content(j.dump(4), "application/json");
    });

    svr.listen("0.0.0.0", 8080);
    return 0;
}
```

### HTTP Client

```cpp
#include <httplib.h>
#include <iostream>

int main() {
    httplib::Client cli("http://localhost:8080");

    auto res = cli.Get("/api/info");
    if (res && res->status == 200) {
        std::cout << res->body << "\n";
    }

    return 0;
}
```

### Static File Serving

```cpp
#include <httplib.h>

int main() {
    httplib::Server svr;

    svr.set_mount_point("/", "./public");

    svr.listen("0.0.0.0", 8080);
    return 0;
}
```

### Graceful Shutdown

```cpp
#include <httplib.h>

int main() {
    httplib::Server svr;

    svr.Get("/stop", [&](const httplib::Request&, httplib::Response& res) {
        res.set_content("Stopping...", "text/plain");
        svr.stop();
    });

    svr.listen("0.0.0.0", 8080);
    return 0;
}
```

---

## cpp-httplib API Conventions

### Namespace

All functionality is in the `httplib` namespace:

```cpp
httplib::Server svr;
httplib::Client cli("http://localhost:8080");
```

### Server Methods

| Method | Description |
| ------ | ----------- |
| `svr.Get(pattern, handler)` | Register GET route |
| `svr.Post(pattern, handler)` | Register POST route |
| `svr.Put(pattern, handler)` | Register PUT route |
| `svr.Delete(pattern, handler)` | Register DELETE route |
| `svr.Patch(pattern, handler)` | Register PATCH route |
| `svr.Options(pattern, handler)` | Register OPTIONS route |
| `svr.listen(host, port)` | Start listening |
| `svr.stop()` | Stop the server |
| `svr.set_mount_point(path, dir)` | Serve static files |
| `svr.set_logger(logger)` | Set logging callback |
| `svr.set_error_handler(handler)` | Set error handler |

### Request Object

| Member | Description |
| ------ | ----------- |
| `req.method` | HTTP method (GET, POST, etc.) |
| `req.path` | Request path |
| `req.headers` | Request headers (multimap) |
| `req.body` | Request body |
| `req.path_params` | Path parameters (e.g., `:id`) |
| `req.params` | Query parameters |
| `req.has_param(key)` | Check if query parameter exists |
| `req.get_param_value(key)` | Get query parameter value |
| `req.has_header(key)` | Check if header exists |
| `req.get_header_value(key)` | Get header value |

### Response Object

| Method | Description |
| ------ | ----------- |
| `res.set_content(body, type)` | Set response body and content type |
| `res.set_header(key, value)` | Set response header |
| `res.set_redirect(url)` | Set redirect response |
| `res.status` | HTTP status code (default: 200) |

### Client Methods

| Method | Description |
| ------ | ----------- |
| `cli.Get(path)` | Send GET request |
| `cli.Post(path, body, type)` | Send POST request |
| `cli.Put(path, body, type)` | Send PUT request |
| `cli.Delete(path)` | Send DELETE request |
| `cli.Patch(path, body, type)` | Send PATCH request |

---

## Optional Features

### SSL/TLS Support

To enable HTTPS, define `CPPHTTPLIB_OPENSSL_SUPPORT` before including the header and link against OpenSSL:

```cmake
target_compile_definitions(${PROJECT_NAME} PRIVATE CPPHTTPLIB_OPENSSL_SUPPORT)
find_package(OpenSSL REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE OpenSSL::SSL OpenSSL::Crypto)
```

```cpp
#define CPPHTTPLIB_OPENSSL_SUPPORT
#include <httplib.h>

// Use httplib::SSLServer instead of httplib::Server
httplib::SSLServer svr("cert.pem", "key.pem");
```

### Compression Support

To enable gzip/deflate compression, define `CPPHTTPLIB_ZLIB_SUPPORT` and link against zlib:

```cmake
target_compile_definitions(${PROJECT_NAME} PRIVATE CPPHTTPLIB_ZLIB_SUPPORT)
find_package(ZLIB REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE ZLIB::ZLIB)
```

---

## Troubleshooting

### Download Fails

If GitHub is unreachable, you can manually download and place the archive:

```bash
curl -L -o download/cpp-httplib/v0.35.0.tar.gz \
    https://github.com/yhirose/cpp-httplib/archive/refs/tags/v0.35.0.tar.gz
```

Then re-run `cmake ..` and the extraction and installation will proceed from the cached archive.

### Rebuild from Scratch

To force a fresh download, extraction, and install:

```bash
rm -rf download/cpp-httplib
cd build && cmake ..
```

### Header Not Found

Ensure the include directory is correctly configured:

```cmake
target_include_directories(${PROJECT_NAME} PRIVATE ${CPP_HTTPLIB_INSTALL_DIR}/include)
```

The header should be included as:

```cpp
#include <httplib.h>    // OK
// #include "httplib.h" // Also OK but less portable
```

### Linker Error: pthread (Linux/GCC only)

On Linux with GCC/g++, cpp-httplib requires explicit pthread linkage. On macOS with Apple Clang, pthread is linked by default and this step has no effect.

The cmake script uses `Threads::Threads` for cross-platform compatibility:

```cmake
find_package(Threads REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE Threads::Threads)
```

### Compilation Slow

`httplib.h` is a large single-header file (~1MB). This can increase compile times. If this is a concern:

- Use precompiled headers (PCH) to cache the parsed header
- Use `CPPHTTPLIB_HTTPLIB_H` include guard to avoid redundant parsing

---

## References

- [cpp-httplib GitHub Repository](https://github.com/yhirose/cpp-httplib)
- [cpp-httplib README](https://github.com/yhirose/cpp-httplib/blob/master/README.md)
- [HTTP/1.1 Specification (RFC 7230-7235)](https://tools.ietf.org/html/rfc7230)
- [CMake file(DOWNLOAD) Documentation](https://cmake.org/cmake/help/latest/command/file.html#download)
- [CMake execute_process Documentation](https://cmake.org/cmake/help/latest/command/execute_process.html)

# statcpp-rest

[![CI](https://github.com/mitsuruk/statcpp-rest/actions/workflows/ci.yml/badge.svg)](https://github.com/mitsuruk/statcpp-rest/actions/workflows/ci.yml)
[![Docs](https://img.shields.io/badge/docs-online-brightgreen.svg)](https://mitsuruk.github.io/statcpp-rest/)
[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://isocpp.org/)
[![Platform](https://img.shields.io/badge/platform-macOS%20%7C%20Linux-lightgrey.svg)](https://github.com/mitsuruk/statcpp-rest/actions/workflows/ci.yml)
[![Tests](https://img.shields.io/badge/tests-195-brightgreen.svg)](https://github.com/mitsuruk/statcpp-rest/actions/workflows/ci.yml)
[![R Verified](https://img.shields.io/badge/R%20verified-237%20checks-blue.svg)](test/r_validation/)
[![REST API](https://img.shields.io/badge/REST%20API-62%20endpoints-orange.svg)](docs/API_REFERENCE.md)

> REST API server providing 62 statistical endpoints, powered by the [statcpp](https://github.com/mitsuruk/statcpp) C++17 library.
>
> **[日本語版 (Japanese)](README-ja.md)**

## Features

- 62 REST endpoints across 8 categories (descriptive statistics, hypothesis tests, correlation, confidence intervals, effect sizes, regression, ANOVA, multiple testing)
- JSON request/response format
- CSV file input support
- R cross-validated: 237/237 tests passed against R 4.x
- Lightweight, single-binary server (cpp-httplib)

## API Reference

See **[docs/API_REFERENCE.md](docs/API_REFERENCE.md)** for complete endpoint documentation with request/response examples.

## Requirements

- C++17 compiler (Apple Clang 14+ / GCC 9+ / Clang 10+)
- CMake 3.20+
- Dependencies are downloaded automatically during the build (see [Dependencies](#dependencies))

## Dependencies

### Build Dependencies

Libraries linked into the server binary. All are downloaded automatically via CMake during the build.

| Library | URL | Purpose | License |
| --- | --- | --- | --- |
| statcpp | [github.com/mitsuruk/statcpp](https://github.com/mitsuruk/statcpp) | Statistical computation (descriptive statistics, hypothesis tests, regression, etc.) | MIT |
| nlohmann/json | [github.com/nlohmann/json](https://github.com/nlohmann/json) | JSON parsing and serialization | MIT |
| cpp-httplib | [github.com/yhirose/cpp-httplib](https://github.com/yhirose/cpp-httplib) | HTTP server (header-only) | MIT |

### Test Dependencies

Tools used for testing only. Not linked into the server binary.

| Tool | URL | Purpose | License |
| --- | --- | --- | --- |
| Google Test | [github.com/google/googletest](https://github.com/google/googletest) | C++ unit testing framework (Layer 1: 195 tests) | BSD-3-Clause |
| curl | [curl.se](https://curl.se/) | HTTP client for E2E testing (Layer 2: 13 tests) | curl (MIT-style) |
| jq | [jqlang.github.io/jq](https://jqlang.github.io/jq/) | JSON processor for E2E test assertions | MIT |
| R | [r-project.org](https://www.r-project.org/) | Statistical computing for cross-validation (Layer 3: 237 tests) | GPL-2 \| GPL-3 |

## Build

```bash
# Configure and build (Release)
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build

# With unit tests
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DGTEST=true
cmake --build build
ctest --test-dir build --output-on-failure
```

## Quick Start

```bash
# Start server (default: port 8080, host 127.0.0.1)
./build/statcpp-rest.out

# With custom port
./build/statcpp-rest.out --port 9090

# With verbose logging
./build/statcpp-rest.out --verbose
```

## CLI Options

| Option | Default | Description |
| --- | --- | --- |
| `--port PORT` | `8080` | Listening port (1-65535) |
| `--verbose` | off | Output Debug/Warning messages to stderr |
| `--help`, `-h` | — | Show help and exit |

The server always binds to `127.0.0.1` (localhost only).

## curl Examples

```bash
# Health check
curl http://127.0.0.1:8080/health

# Arithmetic mean
curl -X POST http://127.0.0.1:8080/api/desc/mean \
  -H "Content-Type: application/json" \
  -d '{"data": [1, 2, 3, 4, 5]}'

# One-sample t-test
curl -X POST http://127.0.0.1:8080/api/test/t \
  -H "Content-Type: application/json" \
  -d '{"data": [2.1, 2.5, 2.3, 2.8, 2.0], "options": {"mu": 2.0}}'

# Pearson correlation
curl -X POST http://127.0.0.1:8080/api/corr/pearson \
  -H "Content-Type: application/json" \
  -d '{"data1": [1, 2, 3, 4, 5], "data2": [2, 4, 5, 4, 5]}'

# Simple linear regression
curl -X POST http://127.0.0.1:8080/api/reg/simple \
  -H "Content-Type: application/json" \
  -d '{"data1": [1, 2, 3, 4, 5], "data2": [2.1, 3.9, 6.2, 7.8, 10.1]}'
```

## Endpoint Categories

| Category | Endpoints | Description |
| --- | --- | --- |
| desc | 20 | Descriptive statistics (mean, median, sd, quartiles, skewness, kurtosis, etc.) |
| test | 16 | Hypothesis tests (t, z, F, chi-squared, Shapiro-Wilk, Mann-Whitney, etc.) |
| corr | 4 | Correlation & covariance (Pearson, Spearman, Kendall, covariance) |
| ci | 5 | Confidence intervals (mean, proportion, difference, variance, sample size) |
| effect | 7 | Effect sizes (Cohen's d, Hedges' g, Glass' delta, odds/risk ratio, eta-squared) |
| reg | 5 | Regression (simple, multiple, prediction, residual diagnostics, VIF) |
| anova | 2 | Analysis of variance (one-way ANOVA, Tukey HSD) |
| multiple | 3 | Multiple testing correction (Bonferroni, Holm, Benjamini-Hochberg) |

## Testing

This project has 3 layers of tests, each with a different purpose.

| Layer | Tool | Tests | Purpose |
| --- | --- | --- | --- |
| 1. Unit Tests | Google Test (C++) | 195 | JSON parsing, CSV reader, route handler logic |
| 2. E2E Tests | curl + jq (Bash) | 13 | HTTP status codes, endpoint reachability, error responses |
| 3. R Validation | testthat (R) | 237 | Numerical correctness against R's statistical functions |

### Layer 1: Unit Tests (Google Test)

**Purpose:** Tests internal logic without starting the server. Validates JSON request parsing, CSV file reading, and each route handler's computation at the function level. Covers normal cases, edge cases, and error handling for all 8 endpoint categories.

**Requirements:** Google Test must be installed separately in your development environment.

- macOS: `brew install googletest`
- Ubuntu: `sudo apt-get install -y libgtest-dev`

**Note:** The `-DGTEST=true` flag switches the build target from the server binary to the test binary. Use a separate build directory or clean rebuild when switching between server and test builds.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DGTEST=true
cmake --build build
ctest --test-dir build --output-on-failure
```

### Layer 2: E2E Tests (curl + jq)

**Purpose:** Tests the server as a black box over HTTP. Verifies that each endpoint category returns HTTP 200 with `{"status":"ok"}`, and that error cases (malformed JSON, unknown endpoint, empty data) return the correct HTTP status codes (400, 404).

**Requirements:** `curl`, `jq`.

```bash
./test/e2e_test.sh [PORT]
```

The script automatically starts the server, runs 13 endpoint smoke tests (1 per category + error cases), and stops the server. Default port: 18080.

### Layer 3: R Cross-Validation (237 tests)

**Purpose:** Validates the numerical correctness of all 62 endpoints by comparing results against R's statistical functions (`t.test`, `cor.test`, `shapiro.test`, etc.). Ensures that statcpp-rest produces the same values as R within floating-point tolerance.

#### R Requirements

- R 4.x
- Required packages: `httr2`, `jsonlite`, `testthat`, `e1071`, `effectsize`, `nortest`

#### Install R packages

```r
install.packages(c("httr2", "jsonlite", "testthat", "e1071", "effectsize", "nortest"))
```

#### Verify installation

```bash
Rscript -e '
  pkgs <- c("httr2", "jsonlite", "testthat", "e1071", "effectsize", "nortest")
  cat("R", paste0(R.version$major, ".", R.version$minor), "\n")
  for (p in pkgs) cat(p, as.character(packageVersion(p)), "\n")
'
```

Expected output (version numbers may differ):

```text
R 4.4.2
httr2 1.2.2
jsonlite 2.0.0
testthat 3.3.2
e1071 1.7.17
effectsize 1.0.1
nortest 1.0.4
```

#### Run R validation

```bash
# All-in-one: start server → run tests → stop server
./test/r_validation_test.sh [PORT]

# Or manually:
./build/statcpp-rest.out --port 18080 &
Rscript test/r_validation/run_tests.R 18080
curl http://127.0.0.1:18080/stop
```

## Developer Notes

### Order Statistics and Internal Sorting

The statcpp library requires pre-sorted input for order statistics functions (`median`, `percentile`, `quartiles`, `five_number_summary`, `trimmed_mean`, `iqr`). This is a deliberate design choice for performance — statcpp may be embedded in applications processing large datasets.

**statcpp-rest internally sorts all input data** before calling these functions. API callers do not need to pre-sort their data — the results are always correct regardless of input order.

When adding new endpoints that use statcpp order statistics functions, always call `std::sort()` on the data before passing it to the statcpp function. See [bug.md](../ビジネスモデル/statRest/bug.md) (BUG-001) for the full incident report.

### Why Not a Daemon

statcpp-rest runs as a foreground process by design. It does not daemonize itself (`fork`, `setsid`, PID file management, etc.).

**Reasons:**

- **Simplicity** — Daemonization adds significant complexity (PID file management, log redirection, signal handling, double-fork). For a localhost-only statistical computation server, this complexity is not justified.
- **Transparency** — Logs are displayed directly in the terminal, making debugging straightforward. The user always knows the server is running because the terminal is occupied.
- **Safety** — A foreground process terminates when the terminal closes, preventing orphaned processes from silently consuming resources or holding ports.

**Running in the background** — If persistent execution is needed, use external tools rather than built-in daemonization:

```bash
# nohup (survives terminal close)
nohup ./build/statcpp-rest.out --port 8080 > /dev/null 2>&1 &

# Stop
curl http://127.0.0.1:8080/stop
```

### Debugging

Use `--verbose` to enable request-level logging to stderr. Each request is logged with method, path, HTTP status code, and processing time.

```bash
# Log to terminal
./build/statcpp-rest.out --verbose

# Log to file
./build/statcpp-rest.out --verbose 2> debug.log

# Log to both terminal and file
./build/statcpp-rest.out --verbose 2>&1 | tee debug.log
```

Sample `--verbose` output:

```text
[2026-03-04 01:29:52] [INFO] statcpp-rest v0.1.0
[2026-03-04 01:29:52] [INFO] Listening on http://127.0.0.1:8080
[2026-03-04 01:29:52] [DEBUG] POST /api/desc/mean -> 200 (0ms)
[2026-03-04 01:29:52] [DEBUG] POST /api/test/t -> 200 (1ms)
[2026-03-04 01:29:52] [DEBUG] POST /api/desc/mean -> 400 (0ms)
```

To inspect request/response JSON bodies, use curl:

```bash
# View response JSON
curl -s -X POST http://127.0.0.1:8080/api/desc/mean \
  -H "Content-Type: application/json" \
  -d '{"data": [1, 2, 3, 4, 5]}' | jq .
```

```json
{
  "command": "desc.mean",
  "result": {
    "mean": 3.0
  },
  "status": "ok"
}
```

```bash
# View request/response headers and body
curl -v -X POST http://127.0.0.1:8080/api/desc/mean \
  -H "Content-Type: application/json" \
  -d '{"data": [1, 2, 3, 4, 5]}'
```

```text
> POST /api/desc/mean HTTP/1.1
> Host: 127.0.0.1:8080
> User-Agent: curl/8.18.0
> Accept: */*
> Content-Type: application/json
> Content-Length: 25
>
< HTTP/1.1 200 OK
< Content-Type: application/json
< Keep-Alive: timeout=5, max=100
< Content-Length: 81
<
{
  "command": "desc.mean",
  "result": {
    "mean": 3.0
  },
  "status": "ok"
}
```

## License

[MIT](LICENSE)

### Dependencies

| Library | License |
| --- | --- |
| [statcpp](https://github.com/mitsuruk/statcpp) | MIT License |
| [nlohmann/json](https://github.com/nlohmann/json) | MIT License |
| [cpp-httplib](https://github.com/yhirose/cpp-httplib) | MIT License |

---

**Note**: This software does not have the same level of numerical stability or edge case handling as commercial statistical software. When using for research or production, we recommend verifying results with other tools.

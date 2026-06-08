#!/usr/bin/env bash
# =============================================================================
# statcpp-rest R Cross-Validation Test Script
#
# Starts the server, runs R tests, and stops the server in one go.
#
# Usage:
#   ./test/r_validation_test.sh [PORT]
#
# Dependencies:
#   - statcpp-rest binary (build/statcpp-rest.out)
#   - Rscript
#   - R packages: httr2, jsonlite, testthat, e1071, effectsize, nortest
# =============================================================================

set -euo pipefail

# ---------------------------------------------------------------------------
# Configuration
# ---------------------------------------------------------------------------

PORT="${1:-18080}"
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
SERVER_BIN="${PROJECT_DIR}/build/statcpp-rest.out"
R_TEST_DIR="${SCRIPT_DIR}/r_validation"
SERVER_PID=""

# ---------------------------------------------------------------------------
# Cleanup (stop server on exit)
# ---------------------------------------------------------------------------

cleanup() {
    if [ -n "$SERVER_PID" ] && kill -0 "$SERVER_PID" 2>/dev/null; then
        echo ""
        echo "Stopping server (PID: ${SERVER_PID})..."
        # First, try to stop via the /stop endpoint
        curl -s "http://127.0.0.1:${PORT}/stop" >/dev/null 2>&1 || true
        sleep 1
        # If still alive, send SIGTERM
        if kill -0 "$SERVER_PID" 2>/dev/null; then
            kill "$SERVER_PID" 2>/dev/null || true
            wait "$SERVER_PID" 2>/dev/null || true
        fi
        echo "Server stopped."
    fi
}

trap cleanup EXIT

# ---------------------------------------------------------------------------
# Prerequisites check
# ---------------------------------------------------------------------------

if [ ! -x "$SERVER_BIN" ]; then
    echo "Error: Server binary not found: ${SERVER_BIN}"
    echo "Run 'cmake --build build' first."
    exit 1
fi

if ! command -v Rscript >/dev/null 2>&1; then
    echo "Error: Rscript not found. Install R first."
    exit 1
fi

# Check if port is already in use
if curl -s "http://127.0.0.1:${PORT}/health" >/dev/null 2>&1; then
    echo "Error: Port ${PORT} is already in use."
    exit 1
fi

# ---------------------------------------------------------------------------
# Start server
# ---------------------------------------------------------------------------

echo "=== statcpp-rest R Validation (port: ${PORT}) ==="
echo ""
echo "Starting server..."
"$SERVER_BIN" --port "$PORT" &
SERVER_PID=$!

# Wait for server to start (up to 10 seconds)
for i in $(seq 1 20); do
    if curl -s "http://127.0.0.1:${PORT}/health" >/dev/null 2>&1; then
        echo "Server is ready (PID: ${SERVER_PID})"
        echo ""
        break
    fi
    if [ "$i" -eq 20 ]; then
        echo "Error: Server failed to start within 10 seconds."
        exit 1
    fi
    sleep 0.5
done

# ---------------------------------------------------------------------------
# Run R tests
# ---------------------------------------------------------------------------

echo "Running R validation tests..."
echo ""

Rscript "${R_TEST_DIR}/run_tests.R" "$PORT"
EXIT_CODE=$?

# ---------------------------------------------------------------------------
# Results
# ---------------------------------------------------------------------------

echo ""
if [ "$EXIT_CODE" -eq 0 ]; then
    echo "=== R Validation: ALL PASSED ==="
else
    echo "=== R Validation: SOME TESTS FAILED ==="
fi

exit "$EXIT_CODE"

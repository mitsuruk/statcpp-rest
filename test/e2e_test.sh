#!/usr/bin/env bash
# =============================================================================
# statcpp-rest E2E Test Script
#
# Starts the server, runs E2E tests, and stops the server in one go.
#
# Usage:
#   ./test/e2e_test.sh [PORT]
#
# Dependencies:
#   - statcpp-rest binary (build/statcpp-rest.out)
#   - curl, jq
# =============================================================================

set -euo pipefail

# ---------------------------------------------------------------------------
# Configuration
# ---------------------------------------------------------------------------

PORT="${1:-18080}"
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
SERVER_BIN="${PROJECT_DIR}/build/statcpp-rest.out"
BASE_URL="http://127.0.0.1:${PORT}"
SERVER_PID=""

PASS=0
FAIL=0

# ---------------------------------------------------------------------------
# Cleanup (stop server on exit)
# ---------------------------------------------------------------------------

cleanup() {
    if [ -n "$SERVER_PID" ] && kill -0 "$SERVER_PID" 2>/dev/null; then
        echo ""
        echo "Stopping server (PID: ${SERVER_PID})..."
        curl -s "${BASE_URL}/stop" >/dev/null 2>&1 || true
        sleep 1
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

if ! command -v curl >/dev/null 2>&1; then
    echo "Error: curl not found."
    exit 1
fi

if ! command -v jq >/dev/null 2>&1; then
    echo "Error: jq not found."
    exit 1
fi

# Check if port is already in use
if curl -s "${BASE_URL}/health" >/dev/null 2>&1; then
    echo "Error: Port ${PORT} is already in use."
    exit 1
fi

# ---------------------------------------------------------------------------
# Start server
# ---------------------------------------------------------------------------

echo "=== statcpp-rest E2E Tests (port: ${PORT}) ==="
echo ""
echo "Starting server..."
"$SERVER_BIN" --port "$PORT" &
SERVER_PID=$!

# Wait for server to start (up to 10 seconds)
for i in $(seq 1 20); do
    if curl -s "${BASE_URL}/health" >/dev/null 2>&1; then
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
# Helper functions
# ---------------------------------------------------------------------------

## @brief Evaluate test result
## @param $1 Test name
## @param $2 Expected status code
## @param $3 Actual status code
## @param $4 Response body
## @param $5 Expected jq filter (optional)
## @param $6 Expected jq result (optional)
check() {
    local test_name="$1"
    local expected_status="$2"
    local actual_status="$3"
    local body="$4"
    local jq_filter="${5:-}"
    local jq_expected="${6:-}"

    if [ "$actual_status" != "$expected_status" ]; then
        echo "FAIL: ${test_name} (HTTP ${actual_status}, expected ${expected_status})"
        echo "  Body: ${body}"
        FAIL=$((FAIL + 1))
        return
    fi

    if [ -n "$jq_filter" ] && [ -n "$jq_expected" ]; then
        local actual
        actual=$(echo "$body" | jq -r "$jq_filter" 2>/dev/null || echo "__jq_error__")
        if [ "$actual" != "$jq_expected" ]; then
            echo "FAIL: ${test_name} (jq '${jq_filter}' = '${actual}', expected '${jq_expected}')"
            echo "  Body: ${body}"
            FAIL=$((FAIL + 1))
            return
        fi
    fi

    echo "PASS: ${test_name}"
    PASS=$((PASS + 1))
}

## @brief Send a POST request and retrieve the status code and body
post() {
    local path="$1"
    local data="$2"
    local response
    response=$(curl -s -w "\n%{http_code}" -X POST "${BASE_URL}${path}" \
        -H 'Content-Type: application/json' -d "$data" 2>/dev/null)
    local status
    status=$(echo "$response" | tail -n1)
    local body
    body=$(echo "$response" | sed '$d')
    echo "${status}|${body}"
}

## @brief Send a GET request and retrieve the status code and body
get() {
    local path="$1"
    local response
    response=$(curl -s -w "\n%{http_code}" "${BASE_URL}${path}" 2>/dev/null)
    local status
    status=$(echo "$response" | tail -n1)
    local body
    body=$(echo "$response" | sed '$d')
    echo "${status}|${body}"
}

# ---------------------------------------------------------------------------
# Begin tests
# ---------------------------------------------------------------------------

# 1. Health check
result=$(get "/health")
status="${result%%|*}"
body="${result#*|}"
check "GET /health" "200" "$status" "$body" ".status" "ok"

# 2. API root info
result=$(get "/")
status="${result%%|*}"
body="${result#*|}"
check "GET / (API info)" "200" "$status" "$body" ".name" "statcpp-rest"

# ---------------------------------------------------------------------------
# 3. desc category
# ---------------------------------------------------------------------------

result=$(post "/api/desc/mean" '{"data":[1,2,3,4,5]}')
status="${result%%|*}"
body="${result#*|}"
check "POST /api/desc/mean" "200" "$status" "$body" ".status" "ok"

# ---------------------------------------------------------------------------
# 4. test category
# ---------------------------------------------------------------------------

result=$(post "/api/test/t" '{"data":[1,2,3,4,5],"options":{"mu":0}}')
status="${result%%|*}"
body="${result#*|}"
check "POST /api/test/t (one-sample)" "200" "$status" "$body" ".status" "ok"

# ---------------------------------------------------------------------------
# 5. corr category
# ---------------------------------------------------------------------------

result=$(post "/api/corr/pearson" '{"data1":[1,2,3,4,5],"data2":[2,4,6,8,10]}')
status="${result%%|*}"
body="${result#*|}"
check "POST /api/corr/pearson" "200" "$status" "$body" ".status" "ok"

# ---------------------------------------------------------------------------
# 6. ci category
# ---------------------------------------------------------------------------

result=$(post "/api/ci/mean" '{"data":[1,2,3,4,5,6,7,8,9,10]}')
status="${result%%|*}"
body="${result#*|}"
check "POST /api/ci/mean" "200" "$status" "$body" ".status" "ok"

# ---------------------------------------------------------------------------
# 7. effect category
# ---------------------------------------------------------------------------

result=$(post "/api/effect/cohens-d" '{"data":[1,2,3,4,5],"options":{"mu":0}}')
status="${result%%|*}"
body="${result#*|}"
check "POST /api/effect/cohens-d" "200" "$status" "$body" ".status" "ok"

# ---------------------------------------------------------------------------
# 8. reg category
# ---------------------------------------------------------------------------

result=$(post "/api/reg/simple" '{"data1":[1,2,3,4,5],"data2":[2,4,6,8,10]}')
status="${result%%|*}"
body="${result#*|}"
check "POST /api/reg/simple" "200" "$status" "$body" ".status" "ok"

# ---------------------------------------------------------------------------
# 9. anova category
# ---------------------------------------------------------------------------

result=$(post "/api/anova/oneway" '{"groups":[[1,2,3],[4,5,6],[7,8,9]]}')
status="${result%%|*}"
body="${result#*|}"
check "POST /api/anova/oneway" "200" "$status" "$body" ".status" "ok"

# ---------------------------------------------------------------------------
# 10. multiple category
# ---------------------------------------------------------------------------

result=$(post "/api/multiple/bonferroni" '{"p_values":[0.01,0.04,0.03]}')
status="${result%%|*}"
body="${result#*|}"
check "POST /api/multiple/bonferroni" "200" "$status" "$body" ".status" "ok"

# ---------------------------------------------------------------------------
# 11. Error case tests
# ---------------------------------------------------------------------------

# Malformed JSON
result=$(post "/api/desc/mean" 'not json')
status="${result%%|*}"
body="${result#*|}"
check "Malformed JSON → 400" "400" "$status" "$body" ".status" "error"

# Non-existent endpoint -> 404
result=$(post "/api/nonexistent" '{}')
status="${result%%|*}"
body="${result#*|}"
check "Unknown endpoint → 404" "404" "$status" "$body"

# Empty data
result=$(post "/api/desc/mean" '{"data":[]}')
status="${result%%|*}"
body="${result#*|}"
check "Empty data → 400" "400" "$status" "$body" ".status" "error"

# Contingency table with a zero row total (statistic undefined) -> 400
result=$(post "/api/test/chisq-independence" '{"table":[[0,0],[1,2]]}')
status="${result%%|*}"
body="${result#*|}"
check "Chi-squared zero row total → 400" "400" "$status" "$body" ".status" "error"

# ---------------------------------------------------------------------------
# Results
# ---------------------------------------------------------------------------

echo ""
echo "=== Results: ${PASS} passed, ${FAIL} failed ==="

if [ "$FAIL" -gt 0 ]; then
    exit 1
fi

# =============================================================================
# helpers.R — Common helpers for R cross-validation
# =============================================================================

library(httr2)
library(jsonlite)

# --- Connection settings ------------------------------------------------------

#' Get the server base URL
#' @return A string in the format "http://127.0.0.1:<PORT>"
get_base_url <- function() {
  port <- Sys.getenv("STATCPP_REST_PORT", unset = "8080")
  paste0("http://127.0.0.1:", port)
}

# --- API helpers ---------------------------------------------------------------

#' Send a POST request to the statcpp-rest API and return the response JSON
#' @param path Endpoint path (e.g., "/api/desc/mean")
#' @param body Request body (R list)
#' @return Parsed response JSON as an R list
post_api <- function(path, body) {
  url <- paste0(get_base_url(), path)
  resp <- request(url) |>
    req_headers("Content-Type" = "application/json") |>
    req_body_json(body, auto_unbox = TRUE) |>
    req_perform()
  resp_body_json(resp)
}

# --- Server health check ------------------------------------------------------

#' Check if the server is running
#' @param port Port number
check_server_health <- function(port) {
  url <- paste0("http://127.0.0.1:", port, "/health")
  tryCatch({
    resp <- request(url) |> req_perform()
    body <- resp_body_json(resp)
    if (!identical(body$status, "ok")) stop("unexpected health response")
    message("Server is running on port ", port)
  }, error = function(e) {
    stop("Server is not running on port ", port, ". Start it first.\n",
         e$message)
  })
}

# --- Tolerance constants -------------------------------------------------------

TOL_BASIC     <- 1e-10  # Basic statistics (mean, sd, var, percentile, etc.)
TOL_STATISTIC <- 1e-8   # Test statistics, regression coefficients, effect sizes
TOL_PVALUE    <- 1e-6   # p-values
TOL_CI        <- 1e-8   # Confidence intervals

# --- Test datasets -------------------------------------------------------------

# Small sample (n=3)
data_small <- c(2.5, 3.1, 4.7)

# Medium sample (n=100) — fixed seed
set.seed(42)
data_medium <- round(rnorm(100, 25, 5), 1)

# Large sample (n=10000) — fixed seed
set.seed(42)
data_large <- round(rnorm(10000, 50, 10), 2)

# Integer data
data_integers <- as.numeric(1:10)

# Data with ties (for rank-based tests)
data_with_ties <- c(1, 2, 2, 3, 3, 3, 4, 4, 5)

# Data including negative values
data_negative <- c(-5, -3, -1, 0, 1, 3, 5)

# Positive values only (for geometric mean, harmonic mean)
data_positive_only <- c(1.5, 2.3, 3.7, 4.1, 5.9)

# Bimodal data (for mode)
data_bimodal <- c(1, 1, 1, 2, 2, 5, 5, 5, 6, 6)

# --- Two-group data -----------------------------------------------------------

set.seed(123)
d1 <- round(rnorm(50, 20, 3), 1)

set.seed(456)
d2 <- round(rnorm(50, 22, 4), 1)

# --- Three-group data (for ANOVA, Kruskal-Wallis) -----------------------------

set.seed(789)
group1 <- round(rnorm(20, 10, 2), 1)
group2 <- round(rnorm(20, 12, 2), 1)
group3 <- round(rnorm(20, 14, 2), 1)
groups_3 <- list(group1, group2, group3)

# --- Regression data ----------------------------------------------------------

# Simple regression
set.seed(100)
reg_x <- as.numeric(1:20)
reg_y <- 2 + 3 * reg_x + round(rnorm(20, 0, 2), 2)

# Multiple regression
set.seed(200)
X_mat <- matrix(round(rnorm(60, 0, 1), 2), ncol = 3)
y_vec <- as.numeric(X_mat %*% c(1, 2, -1) + round(rnorm(20, 0, 0.5), 2))

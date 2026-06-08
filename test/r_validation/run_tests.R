#!/usr/bin/env Rscript
# =============================================================================
# run_tests.R — statcpp-rest R cross-validation entry point
#
# Usage:
#   cd test/r_validation && Rscript run_tests.R [PORT]
#   or
#   Rscript test/r_validation/run_tests.R [PORT]
#
# Prerequisites:
#   statcpp-rest server must be running on the specified port (default: 8080)
#
# Required packages:
#   httr2, jsonlite, testthat, e1071, effectsize, nortest
# =============================================================================

# Get the script directory
get_script_dir <- function() {
  # When invoked via Rscript
  args <- commandArgs(trailingOnly = FALSE)
  file_arg <- grep("^--file=", args, value = TRUE)
  if (length(file_arg) > 0) {
    return(normalizePath(dirname(sub("^--file=", "", file_arg[1]))))
  }
  # When invoked via source()
  if (!is.null(sys.frame(1)$ofile)) {
    return(normalizePath(dirname(sys.frame(1)$ofile)))
  }
  # Fallback: current directory
  return(getwd())
}

script_dir <- get_script_dir()

args <- commandArgs(trailingOnly = TRUE)
port <- ifelse(length(args) >= 1, as.integer(args[1]), 8080L)
Sys.setenv(STATCPP_REST_PORT = port)

# Load helpers
source(file.path(script_dir, "helpers.R"))

# Verify server is running
check_server_health(port)

# Run tests with testthat
library(testthat)

results <- test_dir(script_dir, reporter = "summary")

# Results summary
df <- as.data.frame(results)
total   <- sum(df$nb)
passed  <- sum(df$passed)
failed  <- sum(df$failed)
skipped <- sum(df$skipped)
warnings_count <- sum(df$warning)

message("\n=== R Validation Summary ===")
message("Total:    ", total)
message("Passed:   ", passed)
message("Failed:   ", failed)
message("Skipped:  ", skipped)
message("Warnings: ", warnings_count)

# Exit with code 1 if any failures
quit(status = ifelse(failed > 0, 1, 0))

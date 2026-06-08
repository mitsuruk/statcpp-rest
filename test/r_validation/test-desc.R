# =============================================================================
# test-desc.R — R cross-validation for desc category (descriptive statistics) (20 endpoints)
# =============================================================================

library(testthat)
library(e1071)

# --- mean -------------------------------------------------------------------

test_that("desc/mean: medium dataset", {
  resp <- post_api("/api/desc/mean", list(data = data_medium))
  expect_equal(resp$status, "ok")
  expect_equal(resp$result$mean, mean(data_medium), tolerance = TOL_BASIC)
})

test_that("desc/mean: small dataset", {
  resp <- post_api("/api/desc/mean", list(data = data_small))
  expect_equal(resp$result$mean, mean(data_small), tolerance = TOL_BASIC)
})

test_that("desc/mean: large dataset", {
  resp <- post_api("/api/desc/mean", list(data = data_large))
  expect_equal(resp$result$mean, mean(data_large), tolerance = TOL_BASIC)
})

# --- median -----------------------------------------------------------------

test_that("desc/median: medium dataset", {
  resp <- post_api("/api/desc/median", list(data = data_medium))
  expect_equal(resp$result$median, median(data_medium), tolerance = TOL_BASIC)
})

test_that("desc/median: small dataset", {
  resp <- post_api("/api/desc/median", list(data = data_small))
  expect_equal(resp$result$median, median(data_small), tolerance = TOL_BASIC)
})

# --- sd (standard deviation) --------------------------------------------------

test_that("desc/sd: sample (default)", {
  resp <- post_api("/api/desc/sd", list(data = data_medium))
  expect_equal(resp$result$sd, sd(data_medium), tolerance = TOL_BASIC)
  expect_false(resp$result$population)
})

test_that("desc/sd: population", {
  resp <- post_api("/api/desc/sd", list(
    data = data_medium,
    options = list(population = TRUE)
  ))
  n <- length(data_medium)
  pop_sd <- sd(data_medium) * sqrt((n - 1) / n)
  expect_equal(resp$result$sd, pop_sd, tolerance = TOL_BASIC)
  expect_true(resp$result$population)
})

test_that("desc/sd: small dataset", {
  resp <- post_api("/api/desc/sd", list(data = data_small))
  expect_equal(resp$result$sd, sd(data_small), tolerance = TOL_BASIC)
})

# --- var (variance) -----------------------------------------------------------

test_that("desc/var: sample (default)", {
  resp <- post_api("/api/desc/var", list(data = data_medium))
  expect_equal(resp$result$var, var(data_medium), tolerance = TOL_BASIC)
  expect_false(resp$result$population)
})

test_that("desc/var: population", {
  resp <- post_api("/api/desc/var", list(
    data = data_medium,
    options = list(population = TRUE)
  ))
  n <- length(data_medium)
  pop_var <- var(data_medium) * (n - 1) / n
  expect_equal(resp$result$var, pop_var, tolerance = TOL_BASIC)
  expect_true(resp$result$population)
})

# --- percentile -------------------------------------------------------------

test_that("desc/percentile: p=0.25, 0.50, 0.75", {
  for (p in c(0.25, 0.50, 0.75)) {
    resp <- post_api("/api/desc/percentile", list(
      data = data_medium,
      options = list(p = p)
    ))
    expected <- unname(quantile(data_medium, p, type = 7))
    expect_equal(resp$result$percentile, expected, tolerance = TOL_BASIC,
                 label = paste0("p=", p))
  }
})

test_that("desc/percentile: boundary values p=0.0, p=1.0", {
  resp_0 <- post_api("/api/desc/percentile", list(
    data = data_medium, options = list(p = 0.0)
  ))
  expect_equal(resp_0$result$percentile, min(data_medium), tolerance = TOL_BASIC)

  resp_1 <- post_api("/api/desc/percentile", list(
    data = data_medium, options = list(p = 1.0)
  ))
  expect_equal(resp_1$result$percentile, max(data_medium), tolerance = TOL_BASIC)
})

# --- quartiles --------------------------------------------------------------

test_that("desc/quartiles: medium dataset", {
  resp <- post_api("/api/desc/quartiles", list(data = data_medium))
  q <- unname(quantile(data_medium, c(0.25, 0.50, 0.75), type = 7))
  expect_equal(resp$result$q1, q[1], tolerance = TOL_BASIC)
  expect_equal(resp$result$q2, q[2], tolerance = TOL_BASIC)
  expect_equal(resp$result$q3, q[3], tolerance = TOL_BASIC)
})

# --- skewness -----------------------------------------------------------------

test_that("desc/skewness: medium dataset (Type 2)", {
  resp <- post_api("/api/desc/skewness", list(data = data_medium))
  expected <- e1071::skewness(data_medium, type = 2)
  expect_equal(resp$result$skewness, expected, tolerance = TOL_BASIC)
})

test_that("desc/skewness: symmetric data, approximately 0", {
  resp <- post_api("/api/desc/skewness", list(data = data_negative))
  expected <- e1071::skewness(data_negative, type = 2)
  expect_equal(resp$result$skewness, expected, tolerance = TOL_BASIC)
})

test_that("desc/skewness: large dataset", {
  resp <- post_api("/api/desc/skewness", list(data = data_large))
  expected <- e1071::skewness(data_large, type = 2)
  expect_equal(resp$result$skewness, expected, tolerance = TOL_BASIC)
})

# --- kurtosis -----------------------------------------------------------------

test_that("desc/kurtosis: medium dataset (Type 2, excess)", {
  resp <- post_api("/api/desc/kurtosis", list(data = data_medium))
  expected <- e1071::kurtosis(data_medium, type = 2)
  expect_equal(resp$result$kurtosis, expected, tolerance = TOL_BASIC)
})

test_that("desc/kurtosis: large dataset", {
  resp <- post_api("/api/desc/kurtosis", list(data = data_large))
  expected <- e1071::kurtosis(data_large, type = 2)
  expect_equal(resp$result$kurtosis, expected, tolerance = TOL_BASIC)
})

# --- gmean (geometric mean) ---------------------------------------------------

test_that("desc/gmean: positive values", {
  resp <- post_api("/api/desc/gmean", list(data = data_positive_only))
  expected <- exp(mean(log(data_positive_only)))
  expect_equal(resp$result$gmean, expected, tolerance = TOL_BASIC)
})

# --- hmean (harmonic mean) ----------------------------------------------------

test_that("desc/hmean: positive values", {
  resp <- post_api("/api/desc/hmean", list(data = data_positive_only))
  expected <- length(data_positive_only) / sum(1 / data_positive_only)
  expect_equal(resp$result$hmean, expected, tolerance = TOL_BASIC)
})

# --- trimmed-mean -------------------------------------------------------------

test_that("desc/trimmed-mean: trim=0.1", {
  resp <- post_api("/api/desc/trimmed-mean", list(
    data = data_medium,
    options = list(trim = 0.1)
  ))
  expected <- mean(data_medium, trim = 0.1)
  expect_equal(resp$result$trimmed_mean, expected, tolerance = TOL_BASIC)
})

test_that("desc/trimmed-mean: trim=0.25", {
  resp <- post_api("/api/desc/trimmed-mean", list(
    data = data_medium,
    options = list(trim = 0.25)
  ))
  expected <- mean(data_medium, trim = 0.25)
  expect_equal(resp$result$trimmed_mean, expected, tolerance = TOL_BASIC)
})

# --- mode ---------------------------------------------------------------------

test_that("desc/mode: bimodal data", {
  resp <- post_api("/api/desc/mode", list(data = data_bimodal))
  # data_bimodal: 1,1,1,2,2,5,5,5,6,6 -> modes are 1 and 5 (3 occurrences each)
  expect_true(1 %in% resp$result$modes)
  expect_true(5 %in% resp$result$modes)
  expect_equal(length(resp$result$modes), 2)
})

test_that("desc/mode: integer data (all equal frequency)", {
  resp <- post_api("/api/desc/mode", list(data = data_integers))
  # 1-10 each appear once -> all values are modes
  expect_equal(length(resp$result$modes), 10)
})

# --- range ------------------------------------------------------------------

test_that("desc/range: medium dataset", {
  resp <- post_api("/api/desc/range", list(data = data_medium))
  expected <- diff(range(data_medium))
  expect_equal(resp$result$range, expected, tolerance = TOL_BASIC)
})

# --- iqr --------------------------------------------------------------------

test_that("desc/iqr: medium dataset", {
  resp <- post_api("/api/desc/iqr", list(data = data_medium))
  expected <- IQR(data_medium, type = 7)
  expect_equal(resp$result$iqr, expected, tolerance = TOL_BASIC)
})

# --- cv (coefficient of variation) --------------------------------------------

test_that("desc/cv: medium dataset", {
  resp <- post_api("/api/desc/cv", list(data = data_medium))
  expected <- sd(data_medium) / mean(data_medium)
  expect_equal(resp$result$cv, expected, tolerance = TOL_BASIC)
})

# --- five-number (five-number summary) ----------------------------------------

test_that("desc/five-number: medium dataset", {
  resp <- post_api("/api/desc/five-number", list(data = data_medium))
  q <- unname(quantile(data_medium, c(0, 0.25, 0.50, 0.75, 1.0), type = 7))
  expect_equal(resp$result$min, q[1], tolerance = TOL_BASIC)
  expect_equal(resp$result$q1, q[2], tolerance = TOL_BASIC)
  expect_equal(resp$result$median, q[3], tolerance = TOL_BASIC)
  expect_equal(resp$result$q3, q[4], tolerance = TOL_BASIC)
  expect_equal(resp$result$max, q[5], tolerance = TOL_BASIC)
})

# --- freq (frequency distribution table) --------------------------------------

test_that("desc/freq: integer data", {
  resp <- post_api("/api/desc/freq", list(data = data_integers))
  expect_equal(resp$result$total_count, length(data_integers))
  # Each value appears exactly once
  for (entry in resp$result$entries) {
    expect_equal(entry$count, 1)
    expect_equal(entry$relative_frequency, 1 / length(data_integers),
                 tolerance = TOL_BASIC)
  }
})

test_that("desc/freq: bimodal data totals", {
  resp <- post_api("/api/desc/freq", list(data = data_bimodal))
  expect_equal(resp$result$total_count, length(data_bimodal))
  # Cumulative relative frequency of the last entry should be 1.0
  last_entry <- resp$result$entries[[length(resp$result$entries)]]
  expect_equal(last_entry$cumulative_relative_frequency, 1.0,
               tolerance = TOL_BASIC)
})

# --- se (standard error) ------------------------------------------------------

test_that("desc/se: medium dataset", {
  resp <- post_api("/api/desc/se", list(data = data_medium))
  expected <- sd(data_medium) / sqrt(length(data_medium))
  expect_equal(resp$result$se, expected, tolerance = TOL_BASIC)
})

# --- zscore (z-score) ---------------------------------------------------------

test_that("desc/zscore: medium dataset", {
  resp <- post_api("/api/desc/zscore", list(data = data_medium))
  expected <- as.numeric(scale(data_medium))
  expect_equal(resp$result$mean, mean(data_medium), tolerance = TOL_BASIC)
  expect_equal(resp$result$sd, sd(data_medium), tolerance = TOL_BASIC)
  expect_equal(unlist(resp$result$zscores), expected, tolerance = TOL_BASIC)
})

# --- summary (summary statistics) ---------------------------------------------

test_that("desc/summary: medium dataset", {
  resp <- post_api("/api/desc/summary", list(data = data_medium))
  expect_equal(resp$result$n, length(data_medium))
  expect_equal(resp$result$mean, mean(data_medium), tolerance = TOL_BASIC)
  expect_equal(resp$result$sd, sd(data_medium), tolerance = TOL_BASIC)
  expect_equal(resp$result$min, min(data_medium), tolerance = TOL_BASIC)
  expect_equal(resp$result$max, max(data_medium), tolerance = TOL_BASIC)
  q <- unname(quantile(data_medium, c(0.25, 0.50, 0.75), type = 7))
  expect_equal(resp$result$q1, q[1], tolerance = TOL_BASIC)
  expect_equal(resp$result$median, q[2], tolerance = TOL_BASIC)
  expect_equal(resp$result$q3, q[3], tolerance = TOL_BASIC)
  expect_equal(resp$result$skewness, e1071::skewness(data_medium, type = 2),
               tolerance = TOL_BASIC)
  expect_equal(resp$result$kurtosis, e1071::kurtosis(data_medium, type = 2),
               tolerance = TOL_BASIC)
})

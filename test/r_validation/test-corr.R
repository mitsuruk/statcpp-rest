# =============================================================================
# test-corr.R — R cross-validation for corr category (correlation/covariance) (4 endpoints)
# =============================================================================

library(testthat)

# --- Pearson correlation coefficient ------------------------------------------

test_that("corr/pearson: medium, 2 groups", {
  resp <- post_api("/api/corr/pearson", list(data1 = d1, data2 = d2))
  expected <- cor(d1, d2, method = "pearson")
  expect_equal(resp$result$pearson, expected, tolerance = TOL_BASIC)
})

test_that("corr/pearson: regression data (strong positive correlation)", {
  resp <- post_api("/api/corr/pearson", list(data1 = reg_x, data2 = reg_y))
  expected <- cor(reg_x, reg_y, method = "pearson")
  expect_equal(resp$result$pearson, expected, tolerance = TOL_BASIC)
})

# --- Spearman rank correlation coefficient ------------------------------------

test_that("corr/spearman: medium, 2 groups", {
  resp <- post_api("/api/corr/spearman", list(data1 = d1, data2 = d2))
  expected <- cor(d1, d2, method = "spearman")
  expect_equal(resp$result$spearman, expected, tolerance = TOL_BASIC)
})

# --- Kendall's rank correlation coefficient (tau-b) --------------------------

test_that("corr/kendall: medium, 2 groups", {
  resp <- post_api("/api/corr/kendall", list(data1 = d1, data2 = d2))
  expected <- cor(d1, d2, method = "kendall")
  expect_equal(resp$result$kendall, expected, tolerance = TOL_BASIC)
})

# --- Covariance ---------------------------------------------------------------

test_that("corr/cov: sample (default)", {
  resp <- post_api("/api/corr/cov", list(data1 = d1, data2 = d2))
  expected <- cov(d1, d2)
  expect_equal(resp$result$cov, expected, tolerance = TOL_BASIC)
  expect_false(resp$result$population)
})

test_that("corr/cov: population", {
  resp <- post_api("/api/corr/cov", list(
    data1 = d1, data2 = d2,
    options = list(population = TRUE)
  ))
  n <- length(d1)
  expected <- cov(d1, d2) * (n - 1) / n
  expect_equal(resp$result$cov, expected, tolerance = TOL_BASIC)
  expect_true(resp$result$population)
})

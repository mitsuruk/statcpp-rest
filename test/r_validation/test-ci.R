# =============================================================================
# test-ci.R — R cross-validation for ci category (confidence intervals) (5 endpoints)
# =============================================================================

library(testthat)

# --- ci/mean: t-based (default) -----------------------------------------------

test_that("ci/mean: t-based, 95%", {
  resp <- post_api("/api/ci/mean", list(data = data_medium))
  r <- t.test(data_medium, conf.level = 0.95)
  expect_equal(resp$result$lower, r$conf.int[1], tolerance = TOL_CI)
  expect_equal(resp$result$upper, r$conf.int[2], tolerance = TOL_CI)
  expect_equal(resp$result$point_estimate, mean(data_medium), tolerance = TOL_BASIC)
})

test_that("ci/mean: t-based, 99%", {
  resp <- post_api("/api/ci/mean", list(
    data = data_medium,
    options = list(confidence = 0.99)
  ))
  r <- t.test(data_medium, conf.level = 0.99)
  expect_equal(resp$result$lower, r$conf.int[1], tolerance = TOL_CI)
  expect_equal(resp$result$upper, r$conf.int[2], tolerance = TOL_CI)
})

# --- ci/mean: z-based (sigma specified) ---------------------------------------

test_that("ci/mean: z-based, sigma=5", {
  sigma <- 5
  resp <- post_api("/api/ci/mean", list(
    data = data_medium,
    options = list(sigma = sigma, confidence = 0.95)
  ))
  n <- length(data_medium)
  z <- qnorm(0.975)
  expected_lower <- mean(data_medium) - z * sigma / sqrt(n)
  expected_upper <- mean(data_medium) + z * sigma / sqrt(n)
  expect_equal(resp$result$lower, expected_lower, tolerance = TOL_CI)
  expect_equal(resp$result$upper, expected_upper, tolerance = TOL_CI)
})

# --- ci/prop: Wilson method ---------------------------------------------------

test_that("ci/prop: Wilson, 95%", {
  successes <- 55
  trials <- 100
  resp <- post_api("/api/ci/prop", list(
    successes = successes, trials = trials,
    options = list(confidence = 0.95)
  ))
  # prop.test (correct = FALSE) uses the Wilson method
  r <- prop.test(successes, trials, conf.level = 0.95, correct = FALSE)
  expect_equal(resp$result$lower, r$conf.int[1], tolerance = TOL_CI)
  expect_equal(resp$result$upper, r$conf.int[2], tolerance = TOL_CI)
})

# --- ci/diff: pooled (equal variance) ---------------------------------------

test_that("ci/diff: pooled (equal variance), 95%", {
  resp <- post_api("/api/ci/diff", list(
    data1 = d1, data2 = d2,
    options = list(confidence = 0.95)
  ))
  r <- t.test(d1, d2, var.equal = TRUE, conf.level = 0.95)
  expect_equal(resp$result$lower, r$conf.int[1], tolerance = TOL_CI)
  expect_equal(resp$result$upper, r$conf.int[2], tolerance = TOL_CI)
  expect_equal(resp$result$point_estimate, mean(d1) - mean(d2), tolerance = TOL_BASIC)
})

# --- ci/diff: Welch ----------------------------------------------------------

test_that("ci/diff: Welch, 95%", {
  resp <- post_api("/api/ci/diff", list(
    data1 = d1, data2 = d2,
    options = list(welch = TRUE, confidence = 0.95)
  ))
  r <- t.test(d1, d2, var.equal = FALSE, conf.level = 0.95)
  expect_equal(resp$result$lower, r$conf.int[1], tolerance = TOL_CI)
  expect_equal(resp$result$upper, r$conf.int[2], tolerance = TOL_CI)
})

# --- ci/var: chi-squared distribution based -----------------------------------

test_that("ci/var: 95%", {
  resp <- post_api("/api/ci/var", list(
    data = data_medium,
    options = list(confidence = 0.95)
  ))
  n <- length(data_medium)
  s2 <- var(data_medium)
  lower <- (n - 1) * s2 / qchisq(0.975, df = n - 1)
  upper <- (n - 1) * s2 / qchisq(0.025, df = n - 1)
  expect_equal(resp$result$lower, lower, tolerance = TOL_CI)
  expect_equal(resp$result$upper, upper, tolerance = TOL_CI)
  expect_equal(resp$result$point_estimate, s2, tolerance = TOL_BASIC)
})

# --- ci/sample-size: proportion ----------------------------------------------

test_that("ci/sample-size: proportion", {
  resp <- post_api("/api/ci/sample-size", list(
    options = list(moe = 0.05, confidence = 0.95, type = "proportion")
  ))
  z <- qnorm(0.975)
  # p_estimate default = 0.5
  expected_n <- ceiling(z^2 * 0.5 * 0.5 / 0.05^2)
  expect_equal(resp$result$n, expected_n)
})

# --- ci/sample-size: mean ----------------------------------------------------

test_that("ci/sample-size: mean", {
  resp <- post_api("/api/ci/sample-size", list(
    options = list(moe = 1.0, confidence = 0.95, type = "mean", sigma = 5)
  ))
  z <- qnorm(0.975)
  expected_n <- ceiling(z^2 * 5^2 / 1.0^2)
  expect_equal(resp$result$n, expected_n)
})

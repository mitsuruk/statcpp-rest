# =============================================================================
# test-effect.R — R cross-validation for effect category (effect sizes) (7 endpoints)
# =============================================================================

library(testthat)
library(effectsize)

# --- Cohen's d (two-sample) ---------------------------------------------------

test_that("effect/cohens-d: two-sample", {
  resp <- post_api("/api/effect/cohens-d", list(data1 = d1, data2 = d2))
  # statcpp: (mean1 - mean2) / pooled_sd
  # Verify with manual calculation
  n1 <- length(d1); n2 <- length(d2)
  sp <- sqrt(((n1 - 1) * var(d1) + (n2 - 1) * var(d2)) / (n1 + n2 - 2))
  expected_d <- (mean(d1) - mean(d2)) / sp
  expect_equal(resp$result$d, expected_d, tolerance = TOL_STATISTIC)
})

# --- Cohen's d (one-sample) ---------------------------------------------------

test_that("effect/cohens-d: one-sample", {
  resp <- post_api("/api/effect/cohens-d", list(
    data = data_medium,
    options = list(mu = 25)
  ))
  # Manual calculation: (mean - mu) / sd
  expected_d <- (mean(data_medium) - 25) / sd(data_medium)
  expect_equal(resp$result$d, expected_d, tolerance = TOL_STATISTIC)
})

# --- Hedges' g (two-sample) ---------------------------------------------------

test_that("effect/hedges-g: two-sample", {
  resp <- post_api("/api/effect/hedges-g", list(data1 = d1, data2 = d2))
  # Hedges' g = Cohen's d * J (correction factor)
  n1 <- length(d1); n2 <- length(d2)
  sp <- sqrt(((n1 - 1) * var(d1) + (n2 - 1) * var(d2)) / (n1 + n2 - 2))
  d <- (mean(d1) - mean(d2)) / sp
  # J = 1 - 3 / (4 * (n1 + n2 - 2) - 1)
  j <- 1 - 3 / (4 * (n1 + n2 - 2) - 1)
  expected_g <- d * j
  expect_equal(resp$result$g, expected_g, tolerance = TOL_STATISTIC)
})

# --- Hedges' g (one-sample) ---------------------------------------------------

test_that("effect/hedges-g: one-sample", {
  resp <- post_api("/api/effect/hedges-g", list(
    data = data_medium,
    options = list(mu = 25)
  ))
  n <- length(data_medium)
  d <- (mean(data_medium) - 25) / sd(data_medium)
  j <- 1 - 3 / (4 * (n - 1) - 1)
  expected_g <- d * j
  expect_equal(resp$result$g, expected_g, tolerance = TOL_STATISTIC)
})

# --- Glass' delta -----------------------------------------------------------

test_that("effect/glass-delta: two-sample", {
  resp <- post_api("/api/effect/glass-delta", list(data1 = d1, data2 = d2))
  # Glass' delta: (mean_treatment - mean_control) / sd_control
  # statcpp: data1 = control, data2 = treatment
  expected_delta <- (mean(d2) - mean(d1)) / sd(d1)
  expect_equal(resp$result$delta, expected_delta, tolerance = TOL_STATISTIC)
})

# --- Cohen's h ---------------------------------------------------------------

test_that("effect/cohens-h", {
  p1 <- 0.6
  p2 <- 0.4
  resp <- post_api("/api/effect/cohens-h", list(p1 = p1, p2 = p2))
  expected_h <- 2 * asin(sqrt(p1)) - 2 * asin(sqrt(p2))
  expect_equal(resp$result$h, expected_h, tolerance = TOL_STATISTIC)
})

# --- Odds ratio --------------------------------------------------------------

test_that("effect/odds-ratio", {
  a <- 10; b <- 5; c <- 3; d <- 12
  resp <- post_api("/api/effect/odds-ratio", list(a = a, b = b, c = c, d = d))
  expected <- (a * d) / (b * c)
  expect_equal(resp$result$odds_ratio, expected, tolerance = TOL_STATISTIC)
})

# --- Risk ratio --------------------------------------------------------------

test_that("effect/risk-ratio", {
  a <- 10; b <- 90; c <- 5; d <- 95
  resp <- post_api("/api/effect/risk-ratio", list(a = a, b = b, c = c, d = d))
  expected <- (a / (a + b)) / (c / (c + d))
  expect_equal(resp$result$risk_ratio, expected, tolerance = TOL_STATISTIC)
})

# --- Eta-squared / Omega-squared --------------------------------------------

test_that("effect/eta-squared", {
  # Calculate effect size from ANOVA results
  all_data <- c(group1, group2, group3)
  all_group <- factor(rep(1:3, each = 20))
  r <- anova(lm(all_data ~ all_group))
  ss_effect <- r$`Sum Sq`[1]
  ss_total <- sum(r$`Sum Sq`)
  ms_error <- r$`Mean Sq`[2]
  df_effect <- r$Df[1]

  resp <- post_api("/api/effect/eta-squared", list(
    ss_effect = ss_effect, ss_total = ss_total,
    ms_error = ms_error, df_effect = df_effect
  ))
  expected_eta <- ss_effect / ss_total
  expected_omega <- (ss_effect - df_effect * ms_error) /
                    (ss_total + ms_error)
  expect_equal(resp$result$eta_squared, expected_eta, tolerance = TOL_STATISTIC)
  expect_equal(resp$result$omega_squared, expected_omega, tolerance = TOL_STATISTIC)
})

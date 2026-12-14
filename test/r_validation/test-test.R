# =============================================================================
# test-test.R — R cross-validation for test category (statistical tests) (16 endpoints)
# =============================================================================

library(testthat)
library(nortest)

# --- t-test (one-sample) ------------------------------------------------------

test_that("test/t: one-sample, two-sided", {
  resp <- post_api("/api/test/t", list(
    data = data_medium,
    options = list(mu = 25, type = "one-sample")
  ))
  r <- t.test(data_medium, mu = 25, alternative = "two.sided")
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
  expect_equal(resp$result$df, unname(r$parameter), tolerance = TOL_STATISTIC)
})

test_that("test/t: one-sample, less", {
  resp <- post_api("/api/test/t", list(
    data = data_medium,
    options = list(mu = 25, type = "one-sample", alternative = "less")
  ))
  r <- t.test(data_medium, mu = 25, alternative = "less")
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
})

test_that("test/t: one-sample, greater", {
  resp <- post_api("/api/test/t", list(
    data = data_medium,
    options = list(mu = 25, type = "one-sample", alternative = "greater")
  ))
  r <- t.test(data_medium, mu = 25, alternative = "greater")
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
})

# --- t-test (two-sample, equal variance assumption) ---------------------------

test_that("test/t: two-sample, equal variance", {
  resp <- post_api("/api/test/t", list(
    data1 = d1, data2 = d2,
    options = list(type = "two-sample")
  ))
  r <- t.test(d1, d2, var.equal = TRUE)
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
  expect_equal(resp$result$df, unname(r$parameter), tolerance = TOL_STATISTIC)
})

# --- t-test (paired) ----------------------------------------------------------

test_that("test/t: paired", {
  resp <- post_api("/api/test/t", list(
    data1 = d1, data2 = d2,
    options = list(type = "paired")
  ))
  r <- t.test(d1, d2, paired = TRUE)
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
  expect_equal(resp$result$df, unname(r$parameter), tolerance = TOL_STATISTIC)
})

# --- Welch's t-test -----------------------------------------------------------

test_that("test/welch: two-sided", {
  resp <- post_api("/api/test/welch", list(data1 = d1, data2 = d2))
  r <- t.test(d1, d2, var.equal = FALSE)
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
  expect_equal(resp$result$df, unname(r$parameter), tolerance = TOL_STATISTIC)
})

test_that("test/welch: less", {
  resp <- post_api("/api/test/welch", list(
    data1 = d1, data2 = d2,
    options = list(alternative = "less")
  ))
  r <- t.test(d1, d2, var.equal = FALSE, alternative = "less")
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
})

# --- z-test ------------------------------------------------------------------

test_that("test/z: two-sided", {
  sigma <- 5
  mu0 <- 25
  resp <- post_api("/api/test/z", list(
    data = data_medium,
    options = list(sigma = sigma, mu = mu0)
  ))
  # Manual calculation in R
  n <- length(data_medium)
  z_stat <- (mean(data_medium) - mu0) / (sigma / sqrt(n))
  p_val <- 2 * pnorm(-abs(z_stat))
  expect_equal(resp$result$statistic, z_stat, tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, p_val, tolerance = TOL_PVALUE)
})

test_that("test/z: less", {
  sigma <- 5
  mu0 <- 26
  resp <- post_api("/api/test/z", list(
    data = data_medium,
    options = list(sigma = sigma, mu = mu0, alternative = "less")
  ))
  n <- length(data_medium)
  z_stat <- (mean(data_medium) - mu0) / (sigma / sqrt(n))
  p_val <- pnorm(z_stat)
  expect_equal(resp$result$statistic, z_stat, tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, p_val, tolerance = TOL_PVALUE)
})

# --- z-prop (one-sample proportion z-test) ------------------------------------

test_that("test/z-prop: two-sided", {
  successes <- 55
  trials <- 100
  p0 <- 0.5
  resp <- post_api("/api/test/z-prop", list(
    successes = successes, trials = trials,
    options = list(p0 = p0)
  ))
  # Manual calculation
  p_hat <- successes / trials
  z_stat <- (p_hat - p0) / sqrt(p0 * (1 - p0) / trials)
  p_val <- 2 * pnorm(-abs(z_stat))
  expect_equal(resp$result$statistic, z_stat, tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, p_val, tolerance = TOL_PVALUE)
})

# --- z-prop2 (two-sample proportion z-test) -----------------------------------

test_that("test/z-prop2: two-sided", {
  s1 <- 45; t1 <- 100
  s2 <- 55; t2 <- 100
  resp <- post_api("/api/test/z-prop2", list(
    successes1 = s1, trials1 = t1,
    successes2 = s2, trials2 = t2
  ))
  # Manual calculation (pooled proportion)
  p1_hat <- s1 / t1
  p2_hat <- s2 / t2
  p_pool <- (s1 + s2) / (t1 + t2)
  z_stat <- (p1_hat - p2_hat) / sqrt(p_pool * (1 - p_pool) * (1/t1 + 1/t2))
  p_val <- 2 * pnorm(-abs(z_stat))
  expect_equal(resp$result$statistic, z_stat, tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, p_val, tolerance = TOL_PVALUE)
})

# --- F-test ------------------------------------------------------------------

test_that("test/f: two-sided", {
  resp <- post_api("/api/test/f", list(data1 = d1, data2 = d2))
  r <- var.test(d1, d2)
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
  expect_equal(resp$result$df, unname(r$parameter["num df"]), tolerance = TOL_STATISTIC)
})

# --- Shapiro-Wilk test --------------------------------------------------------

test_that("test/shapiro: medium dataset", {
  resp <- post_api("/api/test/shapiro", list(data = data_medium))
  r <- shapiro.test(data_medium)
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
})

test_that("test/shapiro: small dataset (n=3)", {
  resp <- post_api("/api/test/shapiro", list(data = data_small))
  r <- shapiro.test(data_small)
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  # statcpp v0.7.0+ uses the exact p-value formula for n = 3, as R does
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
})

test_that("test/shapiro: small dataset (n=4)", {
  x <- c(1, 2, 4, 7)
  resp <- post_api("/api/test/shapiro", list(data = x))
  r <- shapiro.test(x)
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
})

test_that("test/shapiro: small dataset (n=5)", {
  x <- c(1, 2, 4, 7, 11)
  resp <- post_api("/api/test/shapiro", list(data = x))
  r <- shapiro.test(x)
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
})

# --- Lilliefors test ----------------------------------------------------------

test_that("test/lilliefors: medium dataset", {
  resp <- post_api("/api/test/lilliefors", list(data = data_medium))
  r <- nortest::lillie.test(data_medium)
  # Since statcpp 0.4.0 the D statistic agrees with nortest to ~1e-14.
  expect_equal(resp$result$statistic, unname(r$statistic),
               tolerance = TOL_STATISTIC)
  # This sample gives p ~ 0.61, which is outside the range the Dallal-Wilkinson
  # approximation is published for (p <= 0.10). statcpp reports a value that
  # indicates consistency with normality rather than an accurate p-value, so only
  # the decision is checked here. See the p <= 0.05 case below for exact agreement.
  both_sig <- (resp$result$p_value < 0.05) == (r$p.value < 0.05)
  expect_true(both_sig)
})

test_that("test/lilliefors: inside the published p-value range", {
  # A clearly non-normal sample, giving p ~ 0.0024. Within p <= 0.10 statcpp's
  # Dallal-Wilkinson approximation reproduces nortest::lillie.test exactly.
  skewed <- c(1, 1, 1, 1, 2, 2, 3, 5, 9, 20, 45)
  resp <- post_api("/api/test/lilliefors", list(data = skewed))
  r <- nortest::lillie.test(skewed)
  expect_equal(resp$result$statistic, unname(r$statistic),
               tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
})

# --- Mann-Whitney U test ------------------------------------------------------
# statcpp: normal approximation with continuity correction (the `correct` option
# defaults to true since statcpp 0.2.0, matching wilcox.test's default)

test_that("test/mann-whitney: two-sided", {
  resp <- post_api("/api/test/mann-whitney", list(data1 = d1, data2 = d2))
  r <- wilcox.test(d1, d2, exact = FALSE, correct = TRUE)
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
})

test_that("test/mann-whitney: less", {
  resp <- post_api("/api/test/mann-whitney", list(
    data1 = d1, data2 = d2,
    options = list(alternative = "less")
  ))
  r <- wilcox.test(d1, d2, exact = FALSE, correct = TRUE, alternative = "less")
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
})

# --- Wilcoxon signed-rank test ------------------------------------------------
# statcpp: normal approximation, with continuity correction

test_that("test/wilcoxon: two-sided", {
  resp <- post_api("/api/test/wilcoxon", list(
    data = data_medium,
    options = list(mu = 25)
  ))
  r <- wilcox.test(data_medium, mu = 25, exact = FALSE, correct = TRUE)
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
})

test_that("test/wilcoxon: greater", {
  resp <- post_api("/api/test/wilcoxon", list(
    data = data_medium,
    options = list(mu = 23, alternative = "greater")
  ))
  r <- wilcox.test(data_medium, mu = 23, exact = FALSE, correct = TRUE,
                   alternative = "greater")
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
})

# --- Kruskal-Wallis test ------------------------------------------------------

test_that("test/kruskal-wallis: 3 groups", {
  resp <- post_api("/api/test/kruskal-wallis", list(groups = groups_3))
  # R's kruskal.test accepts list input
  r <- kruskal.test(groups_3)
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
  expect_equal(resp$result$df, unname(r$parameter), tolerance = TOL_STATISTIC)
})

# --- Chi-squared goodness-of-fit test -----------------------------------------

test_that("test/chisq-gof: uniform distribution assumption", {
  observed <- c(20, 25, 30, 25)
  resp <- post_api("/api/test/chisq-gof", list(observed = observed))
  r <- chisq.test(observed)
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
  expect_equal(resp$result$df, unname(r$parameter), tolerance = TOL_STATISTIC)
})

test_that("test/chisq-gof: with specified expected values", {
  observed <- c(20, 25, 30, 25)
  expected <- c(25, 25, 25, 25)
  resp <- post_api("/api/test/chisq-gof", list(
    observed = observed, expected = expected
  ))
  r <- chisq.test(observed, p = expected / sum(expected))
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
})

# --- Chi-squared test of independence -----------------------------------------

test_that("test/chisq-independence: 2x3 table", {
  tbl <- list(c(10, 20, 30), c(20, 15, 25))
  resp <- post_api("/api/test/chisq-independence", list(table = tbl))
  m <- matrix(c(10, 20, 30, 20, 15, 25), nrow = 2, byrow = TRUE)
  r <- chisq.test(m, correct = FALSE)
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
  expect_equal(resp$result$df, unname(r$parameter), tolerance = TOL_STATISTIC)
})

# --- Fisher's exact test ------------------------------------------------------

test_that("test/fisher: 2x2 table, two-sided", {
  resp <- post_api("/api/test/fisher", list(
    table = list(c(10, 5), c(3, 12))
  ))
  # R's matrix is column-major: matrix(c(a, c, b, d), nrow=2)
  # statcpp: table = [[a, b], [c, d]] = [[10, 5], [3, 12]]
  m <- matrix(c(10, 3, 5, 12), nrow = 2)
  r <- fisher.test(m)
  # Compare Fisher's p-value (primary focus is p_value, not odds ratio statistic)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
})

test_that("test/fisher: a, b, c, d specified individually", {
  resp <- post_api("/api/test/fisher", list(a = 10, b = 5, c = 3, d = 12))
  m <- matrix(c(10, 3, 5, 12), nrow = 2)
  r <- fisher.test(m)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
})

# --- Levene's test ------------------------------------------------------------
# statcpp uses median-based Levene's test
# R: manual calculation (one-way ANOVA on absolute deviations from median)

test_that("test/levene: 3 groups", {
  resp <- post_api("/api/test/levene", list(groups = groups_3))
  # Manual calculation: median-based Levene's test
  all_abs_dev <- c()
  all_group <- c()
  for (i in seq_along(groups_3)) {
    med <- median(groups_3[[i]])
    abs_dev <- abs(groups_3[[i]] - med)
    all_abs_dev <- c(all_abs_dev, abs_dev)
    all_group <- c(all_group, rep(i, length(groups_3[[i]])))
  }
  r <- anova(lm(all_abs_dev ~ factor(all_group)))
  expect_equal(resp$result$statistic, r$`F value`[1], tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$`Pr(>F)`[1], tolerance = TOL_PVALUE)
})

# --- Bartlett's test ----------------------------------------------------------

test_that("test/bartlett: 3 groups", {
  resp <- post_api("/api/test/bartlett", list(groups = groups_3))
  r <- bartlett.test(groups_3)
  expect_equal(resp$result$statistic, unname(r$statistic), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$p_value, r$p.value, tolerance = TOL_PVALUE)
  expect_equal(resp$result$df, unname(r$parameter), tolerance = TOL_STATISTIC)
})

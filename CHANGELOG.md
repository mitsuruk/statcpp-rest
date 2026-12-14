# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/).

## [Unreleased]

### Changed

- **statcpp dependency upgraded from v0.4.0 to v0.8.1** (`cmake/statcpp.cmake`).
  No statcpp-rest source change was needed: the server and the tests build with
  the same single warning as before, and all unit, E2E and R validation tests
  pass unchanged. Results for ordinary input differ only in trailing digits
  (about the 10th significant digit or later), from the more accurate t, F,
  chi-squared and studentized range distributions of statcpp 0.7.0 and 0.8.0.
- **CI tests the pinned statcpp**: `ci.yml` checked out the head of statcpp's
  default branch, not the version in `cmake/statcpp.cmake`. It now checks out
  `ref: v0.8.1`. Update both places when statcpp is upgraded.
- **`/api/test/chisq-independence`**: a table with a row or column total of 0
  now returns HTTP 400 ("a row has a zero total"). It returned statistic 0 and
  p = 1, which was wrong because the degrees of freedom counted the empty row.
- **`/api/corr/kendall`**: data in which every value of a variable is tied now
  returns HTTP 400 ("all values are tied in one or both variables") instead of
  tau = 0. The coefficient is undefined there; R's `cor()` returns `NA`.
- **`/api/test/t`, `/api/test/welch`**: the error for constant data now reads
  "zero variance (data are essentially constant)". The status is still 400.
  Data that is constant up to rounding is now rejected too, following the
  criterion of R's `t.test()`.
- **statcpp dependency upgraded from v0.3.0 to v0.4.0** (`cmake/statcpp.cmake`).
  Note that the published `v0.3.0` tag pointed one commit before the v0.3.0 bug
  fixes, so this upgrade delivers both the v0.3.0 and the v0.4.0 corrections.

### Fixed

- **`/api/reg/residuals`**: Cook's distance is now computed with a `(1 - h)^2`
  denominator, matching R's `cooks.distance()`. Values grow by up to about 1.5x
  for high-leverage points; the previous figures under-reported them.
- **`/api/test/lilliefors`**: the p-value now uses the Dallal & Wilkinson (1986)
  approximation. It reproduces `nortest::lillie.test` exactly for p <= 0.10.
  Above 0.10 it indicates consistency with normality rather than an accurate
  value. The D statistic now agrees with R to about 1e-14, where it previously
  deviated by 3.8e-8. The documented example changed from p = 0.0765 to p = 1.0
  against R's 0.9927.
- **`/api/test/z`, `/api/test/z-prop`, `/api/test/z-prop2`**: upper-tail p-values
  no longer collapse to exactly zero for |z| >= 8.30.
- **`/api/test/shapiro`** for n = 3, 4 and 5: the p-value (and W for n = 4, 5)
  now matches R's `shapiro.test()`. For `[1, 2, 4]` it changed from 0.7547 to
  0.6369, R's value.
- **`/api/test/t`** for nearly constant data: the mean is computed with R's
  refinement pass, so t agrees with R. For `[5, 5, 5, 5, 5.000000000001]` and
  mu = 5 it changed from 1.0036 to 0.9991, R's value.
- **`/api/reg/simple`** for an exact fit: `f_p_value` is now 0 instead of `null`
  (R reports F of about 5e32, so p is 0 to double precision).

### Documentation

- Regenerated the response examples in `docs/api/` (en/ja) from the v0.8.1
  server: 30 blocks changed in trailing digits through the statcpp upgrade, and
  8 blocks were stale regardless of the version (rounded values in `ci/mean`
  z-method and `effect/eta-squared`, and wrong values in `effect/cohens-d`
  two-sample, 1.61 -> 2.13, and `reg/predict` multiple, 41.32 -> 41.57). All 144
  response blocks now match the server.
- Tests: Google Test 195 -> 197 (`ShapiroSmallSampleMatchesR`,
  `ChisqIndependenceZeroRowTotalThrows`), E2E 13 -> 14 (chi-squared zero row
  total returns 400), R validation 239 -> 243 checks (Shapiro-Wilk for n = 4
  and 5; the relaxed p-value tolerance for n = 3 is no longer needed). The
  README test counts, which still said 237 R checks, are updated.
- `cmake/statcpp.cmake`, `cmake/statcppCmake.md`: statcpp has 390 public
  functions (was given as 524).
- Regenerated every response example in `docs/api/` from actual server output.
  18 blocks changed, most of them stale since v0.2.0 rather than caused by this
  upgrade.
- `test/r_validation/`: Cook's distance is now compared directly against
  `cooks.distance()`, Mann-Whitney uses `correct = TRUE` to match statcpp's
  default, and Lilliefors gained a case inside the published p-value range where
  agreement is exact. The relaxed tolerance on the Lilliefors statistic is no
  longer needed. 239 checks, all passing.

## [0.2.0] - 2026-03-13

### Added

- 62 REST API endpoints across 8 categories:
  - **desc** (20): Descriptive statistics — summary, mean, median, sd, var, percentile, quartiles, skewness, kurtosis, geometric/harmonic mean, trimmed mean, mode, range, IQR, CV, five-number summary, frequency table, standard error, z-score
  - **test** (16): Hypothesis tests — t-test (one-sample, two-sample, paired), Welch's t, z-test, z-proportion (1 and 2 sample), F-test, Shapiro-Wilk, Lilliefors, Mann-Whitney U, Wilcoxon signed-rank, Kruskal-Wallis, chi-squared (GoF and independence), Fisher's exact, Levene, Bartlett
  - **corr** (4): Correlation & covariance — Pearson, Spearman, Kendall, covariance (sample/population)
  - **ci** (5): Confidence intervals — mean (t/z-based), proportion (Wilson), difference of means (pooled/Welch), variance (chi-squared), sample size estimation
  - **effect** (7): Effect sizes — Cohen's d, Hedges' g, Glass' delta, Cohen's h, odds ratio, risk ratio, eta-squared/omega-squared
  - **reg** (5): Regression — simple linear, multiple linear, prediction (with intervals), residual diagnostics, VIF
  - **anova** (2): Analysis of variance — one-way ANOVA, Tukey HSD post-hoc test
  - **multiple** (3): Multiple testing correction — Bonferroni, Holm, Benjamini-Hochberg (FDR)
- Utility endpoints: `GET /` (API info), `GET /health`, `GET /stop` (dev)
- JSON request/response format with standardized error handling
- CSV file input support with automatic delimiter detection
- Server configuration: `--port`, `--verbose`
- R cross-validation: 237/237 tests passed

### Dependencies

- **statcpp**: v0.2.0

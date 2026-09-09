# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/).

## [Unreleased]

### Changed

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

### Documentation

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

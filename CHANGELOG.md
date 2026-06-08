# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/).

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

# Tolerance Policy — R Cross-Validation

Tolerance policy for comparing statcpp-rest computation results against R results.

## Standard Tolerances

| Category | Constant | Value | Scope |
| --- | --- | --- | --- |
| Basic statistics | `TOL_BASIC` | 1e-10 | mean, median, sd, var, percentile, quartiles, gmean, hmean, range, iqr, cv, se, zscore, pearson, spearman, kendall, cov |
| Test statistics | `TOL_STATISTIC` | 1e-8 | t, z, F, chi-squared, U, W, regression coefficients, R-squared, effect sizes |
| p-values | `TOL_PVALUE` | 1e-6 | p-values for all tests, corrected p-values for multiple testing |
| Confidence intervals | `TOL_CI` | 1e-8 | upper and lower bounds of confidence intervals |

## Definition Differences from R

| Item | statcpp | R Equivalent |
| --- | --- | --- |
| quantile interpolation | type=7 (R default) | `quantile(x, type = 7)` |
| skewness | Type 2 (G1, unbiased estimator) | `e1071::skewness(x, type = 2)` |
| kurtosis | Type 2 (G2, excess, unbiased estimator) | `e1071::kurtosis(x, type = 2)` |
| population sd | `sd * sqrt((n-1)/n)` | manual calculation |
| population var | `var * (n-1)/n` | manual calculation |
| Mann-Whitney U | normal approximation, no continuity correction | `wilcox.test(exact = FALSE, correct = FALSE)` |
| Wilcoxon SR | normal approximation, with continuity correction | `wilcox.test(exact = FALSE, correct = TRUE)` |
| Cohen's d pooled SD | `sqrt(((n1-1)*s1^2 + (n2-1)*s2^2) / (n1+n2-2))` | manual calculation (equivalent to effectsize) |

## Definition Differences Between statcpp and R (Discovered During Testing)

| Item | statcpp Definition | R Equivalent |
| --- | --- | --- |
| standardized_residuals | `e_i / s` (s = residual SE) | manual: `residuals(r) / summary(r)$sigma` |
| studentized_residuals | `e_i / (s * sqrt(1 - h_ii))` (internally studentized) | `rstandard(r)` |
| Cook's distance | `(e_i/s)^2 * h_ii / (p * (1 - h_ii))` | manual (denominator differs from R's `cooks.distance()`) |
| Tukey HSD comparison direction | 0-indexed, (earlier - later) | R uses (later - earlier). Compare by absolute value |

## Relaxed Tolerance Cases

| Endpoint | Item | Standard Tolerance | Relaxed To | Reason |
| --- | --- | --- | --- | --- |
| test/lilliefors | p_value (p > 0.10) | 1e-6 | direction only | The Dallal-Wilkinson approximation statcpp uses is published for p <= 0.10 only. Above that it indicates consistency with normality rather than an accurate value. Within p <= 0.10 the two agree to ~3e-15 and the standard tolerance is applied. |
| test/shapiro (n=3) | p_value | 1e-6 | 0.1 | At minimum sample size, W-to-p conversion implementation differences are large |
| anova/posthoc-tukey | CI width | 1e-8 | 1e-6 | Studentized Range distribution approximation precision difference (1.19e-6) |

## Test Execution Results

- Total tests: 239
- Passed: 239
- Failed: 0
- Skipped: 0

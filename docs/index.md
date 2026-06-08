# statcpp-rest

REST API server providing **62 statistical endpoints**, powered by the [statcpp](https://github.com/mitsuruk/statcpp) C++17 library.

## Features

- 62 REST endpoints across 8 categories (descriptive statistics, hypothesis tests, correlation, confidence intervals, effect sizes, regression, ANOVA, multiple testing)
- JSON request/response format
- CSV file input support
- R cross-validated: 237/237 tests passed against R 4.x
- Lightweight, single-binary server (cpp-httplib)

## Quick Start

```bash
# Build
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build

# Start server
./build/statcpp-rest.out

# Request example
curl -X POST http://127.0.0.1:8080/api/desc/mean \
  -H "Content-Type: application/json" \
  -d '{"data": [1, 2, 3, 4, 5]}'
```

## Endpoint Categories

| Category | Endpoints | Description |
| --- | --- | --- |
| desc | 20 | Descriptive statistics (mean, median, sd, quartiles, skewness, kurtosis, etc.) |
| test | 16 | Hypothesis tests (t, z, F, chi-squared, Shapiro-Wilk, Mann-Whitney, etc.) |
| corr | 4 | Correlation & covariance (Pearson, Spearman, Kendall, covariance) |
| ci | 5 | Confidence intervals (mean, proportion, difference, variance, sample size) |
| effect | 7 | Effect sizes (Cohen's d, Hedges' g, Glass' delta, odds/risk ratio, eta-squared) |
| reg | 5 | Regression (simple, multiple, prediction, residual diagnostics, VIF) |
| anova | 2 | Analysis of variance (one-way ANOVA, Tukey HSD) |
| multiple | 3 | Multiple testing correction (Bonferroni, Holm, Benjamini-Hochberg) |

## Documentation

- [API Reference](API_REFERENCE.md) — Complete endpoint documentation with request/response examples

## License

MIT License

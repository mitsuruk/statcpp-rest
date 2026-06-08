# statcpp-rest API Reference

> **[日本語版 (Japanese)](API_REFERENCE-ja.md)**

## Overview

statcpp-rest provides 62 REST API endpoints for statistical computation across 8 categories.

- **Base URL**: `http://127.0.0.1:8080`
- **Request body size limit**: 10 MB
- **Content-Type**: `application/json`

## Request Format

### Input Patterns

Endpoints accept one of the following input patterns:

> See [curl Examples](#curl-examples) for complete request/response samples.

**Pattern A** — Single data array

```json
{ "data": [1.0, 2.0, 3.0] }
```

**Pattern B** — Two-sample data

```json
{ "data1": [1.0, 2.0], "data2": [3.0, 4.0] }
```

**Pattern C** — Groups array

```json
{ "groups": [[1, 2, 3], [4, 5, 6], [7, 8, 9]] }
```

**Pattern D** — 2x2 contingency table

```json
{ "table": [[10, 5], [3, 20]] }
```

or individual cells:

```json
{ "a": 10, "b": 5, "c": 3, "d": 20 }
```

**Pattern E** — p-value array

```json
{ "p_values": [0.01, 0.05, 0.10] }
```

**Pattern F** — CSV file

```json
{ "file": "/path/to/data.csv", "col": "column_name" }
```

**Pattern G** — Direct parameters

```json
{ "successes": 45, "trials": 100 }
```

**Pattern H** — Matrix input (regression)

```json
{ "X": [[1, 2], [3, 4], [5, 6]], "y": [1.0, 2.0, 3.0] }
```

> **Note**: `data` (or `data1`) and `file` are mutually exclusive. Providing both returns an error.

### Options

Optional parameters are passed via the `options` object:

```json
{
  "data": [1, 2, 3],
  "options": { "population": true, "confidence": 0.99 }
}
```

## Response Format

### Success (HTTP 200)

```json
{
  "command": "desc.mean",
  "result": {
    "mean": 5.0
  },
  "status": "ok"
}
```

### Error (HTTP 400)

```json
{
  "command": "desc.mean",
  "error": "missing 'data' field",
  "status": "error"
}
```

## curl Examples

### Arithmetic mean (desc/mean)

```bash
curl -s -X POST http://127.0.0.1:8080/api/desc/mean \
  -H "Content-Type: application/json" \
  -d '{"data": [2, 4, 4, 4, 5, 5, 7, 9]}' | jq .
```

```json
{
  "command": "desc.mean",
  "result": {
    "mean": 5.0
  },
  "status": "ok"
}
```

### One-sample t-test (test/t)

```bash
curl -s -X POST http://127.0.0.1:8080/api/test/t \
  -H "Content-Type: application/json" \
  -d '{"data": [2.1, 2.5, 2.3, 2.8, 2.0], "options": {"mu": 2.0}}' | jq .
```

```json
{
  "command": "test.t",
  "result": {
    "alternative": "two-sided",
    "df": 4.0,
    "mu": 2.0,
    "p_value": 0.07691369672709514,
    "statistic": 2.3688922485914996,
    "type": "one-sample"
  },
  "status": "ok"
}
```

### Pearson correlation (corr/pearson)

```bash
curl -s -X POST http://127.0.0.1:8080/api/corr/pearson \
  -H "Content-Type: application/json" \
  -d '{"data1": [1, 2, 3, 4, 5], "data2": [2, 4, 5, 4, 5]}' | jq .
```

```json
{
  "command": "corr.pearson",
  "result": {
    "pearson": 0.7745966692414834
  },
  "status": "ok"
}
```

### Error case (missing data field)

```bash
curl -s -X POST http://127.0.0.1:8080/api/desc/mean \
  -H "Content-Type: application/json" \
  -d '{"values": [1, 2, 3]}' | jq .
```

```json
{
  "command": "desc.mean",
  "error": "missing 'data' field",
  "status": "error"
}
```

## Implementation Notes

- Order statistics endpoints (median, percentile, quartiles, five-number, trimmed-mean, iqr) internally sort input data. Callers do not need to pre-sort.
- Skewness uses Type 2 (unbiased estimator G1); kurtosis uses Type 2 (excess, unbiased G2).
- Quantile interpolation uses type 7 (R default).
- Mann-Whitney U uses normal approximation without continuity correction.
- Wilcoxon signed-rank uses normal approximation with continuity correction.

## Endpoint Index

| Category | Method | Path | Description |
| --- | --- | --- | --- |
| utility | GET | `/` | API information |
| utility | GET | `/health` | Health check |
| utility | GET | `/stop` | Server shutdown (dev) |
| [desc](api/desc.md) | POST | `/api/desc/summary` | Summary statistics |
| [desc](api/desc.md) | POST | `/api/desc/mean` | Arithmetic mean |
| [desc](api/desc.md) | POST | `/api/desc/median` | Median |
| [desc](api/desc.md) | POST | `/api/desc/sd` | Standard deviation |
| [desc](api/desc.md) | POST | `/api/desc/var` | Variance |
| [desc](api/desc.md) | POST | `/api/desc/percentile` | Percentile |
| [desc](api/desc.md) | POST | `/api/desc/quartiles` | Quartiles (Q1, Q2, Q3) |
| [desc](api/desc.md) | POST | `/api/desc/skewness` | Skewness |
| [desc](api/desc.md) | POST | `/api/desc/kurtosis` | Kurtosis |
| [desc](api/desc.md) | POST | `/api/desc/gmean` | Geometric mean |
| [desc](api/desc.md) | POST | `/api/desc/hmean` | Harmonic mean |
| [desc](api/desc.md) | POST | `/api/desc/trimmed-mean` | Trimmed mean |
| [desc](api/desc.md) | POST | `/api/desc/mode` | Mode(s) |
| [desc](api/desc.md) | POST | `/api/desc/range` | Range |
| [desc](api/desc.md) | POST | `/api/desc/iqr` | Interquartile range |
| [desc](api/desc.md) | POST | `/api/desc/cv` | Coefficient of variation |
| [desc](api/desc.md) | POST | `/api/desc/five-number` | Five-number summary |
| [desc](api/desc.md) | POST | `/api/desc/freq` | Frequency table |
| [desc](api/desc.md) | POST | `/api/desc/se` | Standard error |
| [desc](api/desc.md) | POST | `/api/desc/zscore` | Z-scores |
| [test](api/test.md) | POST | `/api/test/t` | t-test (one/two-sample, paired) |
| [test](api/test.md) | POST | `/api/test/welch` | Welch's t-test |
| [test](api/test.md) | POST | `/api/test/z` | z-test |
| [test](api/test.md) | POST | `/api/test/z-prop` | One-sample proportion z-test |
| [test](api/test.md) | POST | `/api/test/z-prop2` | Two-sample proportion z-test |
| [test](api/test.md) | POST | `/api/test/f` | F-test |
| [test](api/test.md) | POST | `/api/test/shapiro` | Shapiro-Wilk normality test |
| [test](api/test.md) | POST | `/api/test/lilliefors` | Lilliefors normality test |
| [test](api/test.md) | POST | `/api/test/mann-whitney` | Mann-Whitney U test |
| [test](api/test.md) | POST | `/api/test/wilcoxon` | Wilcoxon signed-rank test |
| [test](api/test.md) | POST | `/api/test/kruskal-wallis` | Kruskal-Wallis test |
| [test](api/test.md) | POST | `/api/test/chisq-gof` | Chi-squared goodness-of-fit |
| [test](api/test.md) | POST | `/api/test/chisq-independence` | Chi-squared independence |
| [test](api/test.md) | POST | `/api/test/fisher` | Fisher's exact test |
| [test](api/test.md) | POST | `/api/test/levene` | Levene's test |
| [test](api/test.md) | POST | `/api/test/bartlett` | Bartlett's test |
| [corr](api/corr.md) | POST | `/api/corr/pearson` | Pearson correlation |
| [corr](api/corr.md) | POST | `/api/corr/spearman` | Spearman correlation |
| [corr](api/corr.md) | POST | `/api/corr/kendall` | Kendall correlation |
| [corr](api/corr.md) | POST | `/api/corr/cov` | Covariance |
| [ci](api/ci.md) | POST | `/api/ci/mean` | CI for mean |
| [ci](api/ci.md) | POST | `/api/ci/prop` | CI for proportion (Wilson) |
| [ci](api/ci.md) | POST | `/api/ci/diff` | CI for difference of means |
| [ci](api/ci.md) | POST | `/api/ci/var` | CI for variance |
| [ci](api/ci.md) | POST | `/api/ci/sample-size` | Required sample size |
| [effect](api/effect.md) | POST | `/api/effect/cohens-d` | Cohen's d |
| [effect](api/effect.md) | POST | `/api/effect/hedges-g` | Hedges' g |
| [effect](api/effect.md) | POST | `/api/effect/glass-delta` | Glass's delta |
| [effect](api/effect.md) | POST | `/api/effect/cohens-h` | Cohen's h |
| [effect](api/effect.md) | POST | `/api/effect/odds-ratio` | Odds ratio |
| [effect](api/effect.md) | POST | `/api/effect/risk-ratio` | Risk ratio |
| [effect](api/effect.md) | POST | `/api/effect/eta-squared` | Eta-squared / omega-squared |
| [reg](api/reg.md) | POST | `/api/reg/simple` | Simple linear regression |
| [reg](api/reg.md) | POST | `/api/reg/multiple` | Multiple linear regression |
| [reg](api/reg.md) | POST | `/api/reg/predict` | Prediction (with intervals) |
| [reg](api/reg.md) | POST | `/api/reg/residuals` | Residual diagnostics |
| [reg](api/reg.md) | POST | `/api/reg/vif` | Variance Inflation Factor |
| [anova](api/anova.md) | POST | `/api/anova/oneway` | One-way ANOVA |
| [anova](api/anova.md) | POST | `/api/anova/posthoc-tukey` | Tukey HSD post-hoc test |
| [multiple](api/multiple.md) | POST | `/api/multiple/bonferroni` | Bonferroni correction |
| [multiple](api/multiple.md) | POST | `/api/multiple/holm` | Holm correction |
| [multiple](api/multiple.md) | POST | `/api/multiple/bh` | Benjamini-Hochberg (FDR) |

---

## Utility

### GET /

Returns API information including version and available utility endpoints.

**Response**

```json
{
  "name": "statcpp-rest",
  "version": "0.1.0",
  "endpoints": ["GET  /", "GET  /health", "GET  /stop"]
}
```

---

### GET /health

Returns server health status.

**Response**

```json
{
  "status": "ok"
}
```

---

### GET /stop

Shuts down the server (development use only).

**Response**

```json
{
  "message": "Server is shutting down..."
}
```

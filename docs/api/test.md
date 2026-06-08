← [API Reference](../API_REFERENCE.md)

## test — Statistical Tests

> **Common options:** `options.alternative` accepts `"two-sided"` (default), `"less"`, or `"greater"` for directional tests.

---

### POST /api/test/t

Performs a t-test (one-sample, two-sample, or paired).

**Input**: Pattern A or Pattern B + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.type` | string | No | `"one-sample"` | `"one-sample"`, `"two-sample"`, `"paired"` |
| `options.mu` | number | No | `0.0` | Hypothesized mean (one-sample only) |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

**Request (one-sample)**

```json
{
  "data": [2.1, 2.5, 2.3, 2.8, 2.0],
  "options": { "mu": 2.0 }
}
```

**Request (two-sample)**

```json
{
  "data1": [5.1, 4.9, 5.3, 5.0, 5.2],
  "data2": [4.2, 4.0, 4.5, 4.1, 4.3],
  "options": { "type": "two-sample" }
}
```

**Request (paired)**

```json
{
  "data1": [85, 90, 78, 92, 88],
  "data2": [80, 85, 75, 88, 82],
  "options": { "type": "paired" }
}
```

**Response**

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

---

### POST /api/test/welch

Performs Welch's t-test for two independent samples with unequal variances.

**Input**: Pattern B + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

**Request**

```json
{
  "data1": [5.1, 4.9, 5.3, 5.0, 5.2],
  "data2": [4.2, 4.0, 4.5, 4.1, 4.3]
}
```

**Response**

```json
{
  "command": "test.welch",
  "result": {
    "alternative": "two-sided",
    "df": 7.7111334002006,
    "p_value": 5.8450659847109065e-05,
    "statistic": 7.902633289178096
  },
  "status": "ok"
}
```

---

### POST /api/test/z

Performs a z-test for a population mean with known standard deviation.

**Input**: Pattern A + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.sigma` | number | **Yes** | — | Known population standard deviation |
| `options.mu` | number | No | `0.0` | Hypothesized population mean |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

**Request**

```json
{
  "data": [52, 48, 55, 51, 49, 53, 50],
  "options": { "sigma": 5.0, "mu": 50.0 }
}
```

**Response**

```json
{
  "command": "test.z",
  "result": {
    "alternative": "two-sided",
    "df": null,
    "mu": 50.0,
    "p_value": 0.5453495686787226,
    "sigma": 5.0,
    "statistic": 0.6047431568147652
  },
  "status": "ok"
}
```

---

### POST /api/test/z-prop

Performs a one-sample z-test for a proportion.

**Input**: Pattern G + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `successes` | integer | Yes | — | Number of successes |
| `trials` | integer | Yes | — | Number of trials |
| `options.p0` | number | **Yes** | — | Hypothesized proportion |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

**Request**

```json
{
  "successes": 58,
  "trials": 100,
  "options": { "p0": 0.5 }
}
```

**Response**

```json
{
  "command": "test.z-prop",
  "result": {
    "alternative": "two-sided",
    "df": null,
    "p0": 0.5,
    "p_value": 0.10959858260917787,
    "statistic": 1.5999999999999992,
    "successes": 58,
    "trials": 100
  },
  "status": "ok"
}
```

---

### POST /api/test/z-prop2

Performs a two-sample z-test for comparing two proportions.

**Input**: Direct parameters + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `successes1` | integer | Yes | — | Successes in sample 1 |
| `trials1` | integer | Yes | — | Trials in sample 1 |
| `successes2` | integer | Yes | — | Successes in sample 2 |
| `trials2` | integer | Yes | — | Trials in sample 2 |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

**Request**

```json
{
  "successes1": 45,
  "trials1": 100,
  "successes2": 35,
  "trials2": 100
}
```

**Response**

```json
{
  "command": "test.z-prop2",
  "result": {
    "alternative": "two-sided",
    "df": null,
    "p_value": 0.14891476288202066,
    "statistic": 1.443375672974065
  },
  "status": "ok"
}
```

---

### POST /api/test/f

Performs an F-test to compare the variances of two independent samples.

**Input**: Pattern B + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

**Request**

```json
{
  "data1": [5.1, 4.9, 5.3, 5.0, 5.2, 4.8],
  "data2": [3.8, 5.2, 2.9, 4.7, 6.1, 3.5]
}
```

**Response**

```json
{
  "command": "test.f",
  "result": {
    "alternative": "two-sided",
    "df": 5.0,
    "df2": 5.0,
    "p_value": 0.000971953594286088,
    "statistic": 0.024881516587677715
  },
  "status": "ok"
}
```

---

### POST /api/test/shapiro

Performs the Shapiro-Wilk test for normality.

**Input**: Pattern A (n >= 3)

**Request**

```json
{
  "data": [0.12, -0.34, 1.23, 0.88, -0.15, 0.67, 0.45, 1.01]
}
```

**Response**

```json
{
  "command": "test.shapiro",
  "result": {
    "alternative": "less",
    "df": 8.0,
    "p_value": 0.7617647198497615,
    "statistic": 0.9550412701456613
  },
  "status": "ok"
}
```

---

### POST /api/test/lilliefors

Performs the Lilliefors test for normality (Kolmogorov-Smirnov with estimated parameters).

**Input**: Pattern A (n >= 4)

**Request**

```json
{
  "data": [1.2, 2.3, 1.8, 2.1, 1.5, 2.7, 1.9, 2.4]
}
```

**Response**

```json
{
  "command": "test.lilliefors",
  "result": {
    "alternative": "greater",
    "df": 8.0,
    "p_value": 0.07646889508057182,
    "statistic": 0.1126878563805338
  },
  "status": "ok"
}
```

---

### POST /api/test/mann-whitney

Performs the Mann-Whitney U test for two independent samples. Uses normal approximation without continuity correction.

**Input**: Pattern B + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

**Request**

```json
{
  "data1": [12, 15, 14, 10, 13],
  "data2": [8, 9, 11, 7, 10]
}
```

**Response**

```json
{
  "command": "test.mann-whitney",
  "result": {
    "alternative": "two-sided",
    "df": 10.0,
    "p_value": 0.021176602820383916,
    "statistic": 23.5
  },
  "status": "ok"
}
```

---

### POST /api/test/wilcoxon

Performs the Wilcoxon signed-rank test. Uses normal approximation with continuity correction.

**Input**: Pattern A + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.mu` | number | No | `0.0` | Hypothesized median |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

**Request**

```json
{
  "data": [2.1, 3.5, 1.8, 4.2, 2.9, 3.1],
  "options": { "mu": 2.0 }
}
```

**Response**

```json
{
  "command": "test.wilcoxon",
  "result": {
    "alternative": "two-sided",
    "df": 6.0,
    "mu": 2.0,
    "p_value": 0.09349243727428869,
    "statistic": 19.0
  },
  "status": "ok"
}
```

---

### POST /api/test/kruskal-wallis

Performs the Kruskal-Wallis H test for three or more independent groups.

**Input**: Pattern C

**Request**

```json
{
  "groups": [
    [6.1, 5.8, 6.3, 5.9],
    [4.2, 4.5, 4.1, 4.8],
    [5.0, 5.3, 4.9, 5.1]
  ]
}
```

**Response**

```json
{
  "command": "test.kruskal-wallis",
  "result": {
    "alternative": "greater",
    "df": 2.0,
    "p_value": 0.00727670649933243,
    "statistic": 9.846153846153848
  },
  "status": "ok"
}
```

---

### POST /api/test/chisq-gof

Performs a chi-squared goodness-of-fit test.

**Input**: `observed` array + optional `expected` array

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `observed` | number[] | Yes | — | Observed frequencies |
| `expected` | number[] | No | uniform | Expected frequencies |

**Request**

```json
{
  "observed": [30, 25, 20, 25],
  "expected": [25, 25, 25, 25]
}
```

**Response**

```json
{
  "command": "test.chisq-gof",
  "result": {
    "alternative": "greater",
    "df": 3.0,
    "p_value": 0.5724067044708798,
    "statistic": 2.0
  },
  "status": "ok"
}
```

---

### POST /api/test/chisq-independence

Performs a chi-squared test of independence on a contingency table.

**Input**: 2D `table` array

**Request**

```json
{
  "table": [
    [40, 10],
    [20, 30]
  ]
}
```

**Response**

```json
{
  "command": "test.chisq-independence",
  "result": {
    "alternative": "greater",
    "df": 1.0,
    "p_value": 4.455709060402491e-05,
    "statistic": 16.666666666666668
  },
  "status": "ok"
}
```

---

### POST /api/test/fisher

Performs Fisher's exact test on a 2x2 contingency table.

**Input**: Pattern D + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `table` | integer[][] | Yes* | — | 2x2 table `[[a, b], [c, d]]` |
| `a`, `b`, `c`, `d` | integer | Yes* | — | Individual cell values (alternative to `table`) |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

*Provide either `table` or individual `a`, `b`, `c`, `d` fields.

**Request (table format)**

```json
{
  "table": [[8, 2], [1, 5]]
}
```

**Response**

```json
{
  "command": "test.fisher",
  "result": {
    "alternative": "two-sided",
    "df": null,
    "p_value": 0.0349650349650349,
    "statistic": 20.0
  },
  "status": "ok"
}
```

> **Note**: The `statistic` field contains the odds ratio for Fisher's exact test.

---

### POST /api/test/levene

Performs Levene's test for equality of variances across groups.

**Input**: Pattern C

**Request**

```json
{
  "groups": [
    [5.1, 4.9, 5.3, 5.0, 5.2],
    [3.8, 5.2, 2.9, 4.7, 6.1],
    [4.0, 4.2, 4.1, 3.9, 4.3]
  ]
}
```

**Response**

```json
{
  "command": "test.levene",
  "result": {
    "alternative": "greater",
    "df": 2.0,
    "p_value": 0.014559910877181448,
    "statistic": 6.142034548944335
  },
  "status": "ok"
}
```

---

### POST /api/test/bartlett

Performs Bartlett's test for equality of variances across groups.

**Input**: Pattern C

**Request**

```json
{
  "groups": [
    [5.1, 4.9, 5.3, 5.0, 5.2],
    [3.8, 5.2, 2.9, 4.7, 6.1],
    [4.0, 4.2, 4.1, 3.9, 4.3]
  ]
}
```

**Response**

```json
{
  "command": "test.bartlett",
  "result": {
    "alternative": "greater",
    "df": 2.0,
    "p_value": 0.0001163637598015077,
    "statistic": 18.117578826109774
  },
  "status": "ok"
}
```

---

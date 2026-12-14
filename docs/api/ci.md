← [API Reference](../API_REFERENCE.md)

## ci — Confidence Intervals

---

### POST /api/ci/mean

Computes the confidence interval for the population mean. Uses the t-distribution by default; switches to the z-distribution when the population standard deviation (`sigma`) is provided.

**Input**: Pattern A + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.confidence` | number | No | `0.95` | Confidence level (0 to 1) |
| `options.sigma` | number | No | — | Known population SD; if provided, uses z-method |

**Request (t-method)**

```json
{
  "data": [23, 25, 28, 30, 22, 27],
  "options": { "confidence": 0.95 }
}
```

**Response**

```json
{
  "command": "ci.mean",
  "result": {
    "confidence_level": 0.95,
    "lower": 22.621534457304648,
    "method": "t",
    "point_estimate": 25.833333333333332,
    "upper": 29.045132209362016
  },
  "status": "ok"
}
```

**Request (z-method)**

```json
{
  "data": [23, 25, 28, 30, 22, 27],
  "options": { "confidence": 0.95, "sigma": 3.0 }
}
```

**Response**

```json
{
  "command": "ci.mean",
  "result": {
    "confidence_level": 0.95,
    "lower": 23.432877493220023,
    "method": "z",
    "point_estimate": 25.833333333333332,
    "sigma": 3.0,
    "upper": 28.23378917344664
  },
  "status": "ok"
}
```

---

### POST /api/ci/prop

Computes the confidence interval for a population proportion using the Wilson score method.

**Input**: Pattern G + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `successes` | integer | Yes | — | Number of successes |
| `trials` | integer | Yes | — | Number of trials |
| `options.confidence` | number | No | `0.95` | Confidence level |

**Request**

```json
{
  "successes": 45,
  "trials": 100,
  "options": { "confidence": 0.95 }
}
```

**Response**

```json
{
  "command": "ci.prop",
  "result": {
    "confidence_level": 0.95,
    "lower": 0.3561453797236467,
    "point_estimate": 0.45,
    "successes": 45,
    "trials": 100,
    "upper": 0.5475539701027973
  },
  "status": "ok"
}
```

---

### POST /api/ci/diff

Computes the confidence interval for the difference between two population means.

**Input**: Pattern B + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.confidence` | number | No | `0.95` | Confidence level |
| `options.welch` | boolean | No | `false` | Use Welch's method (unequal variances) |

**Request**

```json
{
  "data1": [23, 25, 28, 30, 22],
  "data2": [18, 20, 22, 19, 21],
  "options": { "confidence": 0.95 }
}
```

**Response**

```json
{
  "command": "ci.diff",
  "result": {
    "confidence_level": 0.95,
    "lower": 1.768978204505066,
    "method": "pooled",
    "point_estimate": 5.600000000000001,
    "upper": 9.431021795494937
  },
  "status": "ok"
}
```

---

### POST /api/ci/var

Computes the confidence interval for the population variance using the chi-squared distribution.

**Input**: Pattern A + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.confidence` | number | No | `0.95` | Confidence level |

**Request**

```json
{
  "data": [23, 25, 28, 30, 22, 27],
  "options": { "confidence": 0.95 }
}
```

**Response**

```json
{
  "command": "ci.var",
  "result": {
    "confidence_level": 0.95,
    "lower": 3.6495870684548724,
    "point_estimate": 9.366666666666667,
    "upper": 56.34345402957338
  },
  "status": "ok"
}
```

---

### POST /api/ci/sample-size

Calculates the required sample size for a desired margin of error.

**Input**: Options only (no data array)

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.type` | string | No | `"proportion"` | `"proportion"` or `"mean"` |
| `options.moe` | number | **Yes** | — | Desired margin of error |
| `options.confidence` | number | No | `0.95` | Confidence level |
| `options.p_estimate` | number | No | `0.5` | Estimated proportion (proportion type only) |
| `options.sigma` | number | Cond. | — | Population SD (**required** for mean type) |

**Request (proportion)**

```json
{
  "options": { "type": "proportion", "moe": 0.03, "confidence": 0.95 }
}
```

**Response**

```json
{
  "command": "ci.sample-size",
  "result": {
    "confidence": 0.95,
    "moe": 0.03,
    "n": 1068,
    "p_estimate": 0.5,
    "type": "proportion"
  },
  "status": "ok"
}
```

**Request (mean)**

```json
{
  "options": { "type": "mean", "moe": 2.0, "sigma": 10.0, "confidence": 0.95 }
}
```

**Response**

```json
{
  "status": "ok",
  "command": "ci.sample-size",
  "result": {
    "n": 97,
    "type": "mean",
    "moe": 2.0,
    "sigma": 10.0,
    "confidence": 0.95
  }
}
```

---

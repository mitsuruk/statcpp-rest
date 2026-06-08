← [API Reference](../API_REFERENCE.md)

## desc — Descriptive Statistics

> All desc endpoints accept **Pattern A** (data array) or **Pattern F** (CSV file input). Examples below use Pattern A.

---

### POST /api/desc/summary

Computes a comprehensive set of summary statistics for the given data.

**Input**: Pattern A

**Request**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**Response**

```json
{
  "command": "desc.summary",
  "result": {
    "kurtosis": 0.940625,
    "max": 9.0,
    "mean": 5.0,
    "median": 4.5,
    "min": 2.0,
    "n": 8,
    "q1": 4.0,
    "q3": 5.5,
    "sd": 2.138089935299395,
    "skewness": 0.8184875533567996
  },
  "status": "ok"
}
```

---

### POST /api/desc/mean

Computes the arithmetic mean.

**Input**: Pattern A

**Request**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**Response**

```json
{
  "command": "desc.mean",
  "result": {
    "mean": 5.0
  },
  "status": "ok"
}
```

---

### POST /api/desc/median

Computes the median (middle value of sorted data).

**Input**: Pattern A

**Request**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**Response**

```json
{
  "command": "desc.median",
  "result": {
    "median": 4.5
  },
  "status": "ok"
}
```

---

### POST /api/desc/sd

Computes the standard deviation. By default, computes the sample standard deviation (divides by n-1). Set `options.population` to `true` for population standard deviation (divides by n).

**Input**: Pattern A + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.population` | boolean | No | `false` | Use population standard deviation |

**Request (sample SD, default)**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**Response**

```json
{
  "command": "desc.sd",
  "result": {
    "population": false,
    "sd": 2.138089935299395
  },
  "status": "ok"
}
```

**Request (population SD)**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9],
  "options": { "population": true }
}
```

**Response**

```json
{
  "status": "ok",
  "command": "desc.sd",
  "result": {
    "sd": 2.0,
    "population": true
  }
}
```

---

### POST /api/desc/var

Computes the variance. By default, computes the sample variance (divides by n-1). Set `options.population` to `true` for population variance (divides by n).

**Input**: Pattern A + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.population` | boolean | No | `false` | Use population variance |

**Request (sample variance, default)**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**Response**

```json
{
  "command": "desc.var",
  "result": {
    "population": false,
    "var": 4.571428571428571
  },
  "status": "ok"
}
```

**Request (population variance)**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9],
  "options": { "population": true }
}
```

**Response**

```json
{
  "status": "ok",
  "command": "desc.var",
  "result": {
    "var": 4.0,
    "population": true
  }
}
```

---

### POST /api/desc/percentile

Computes the value at a given percentile. The `options.p` parameter is required and must be between 0.0 and 1.0.

**Input**: Pattern A + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.p` | number | **Yes** | — | Percentile to compute (0.0 to 1.0) |

**Request (25th percentile)**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9],
  "options": { "p": 0.25 }
}
```

**Response**

```json
{
  "command": "desc.percentile",
  "result": {
    "p": 0.25,
    "percentile": 4.0
  },
  "status": "ok"
}
```

**Request (90th percentile)**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9],
  "options": { "p": 0.9 }
}
```

**Response**

```json
{
  "status": "ok",
  "command": "desc.percentile",
  "result": {
    "percentile": 7.6,
    "p": 0.9
  }
}
```

---

### POST /api/desc/quartiles

Computes the three quartiles (Q1, Q2, Q3).

**Input**: Pattern A

**Request**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**Response**

```json
{
  "command": "desc.quartiles",
  "result": {
    "q1": 4.0,
    "q2": 4.5,
    "q3": 5.5
  },
  "status": "ok"
}
```

---

### POST /api/desc/skewness

Computes the skewness of the data distribution (Type 2, unbiased estimator G1).

**Input**: Pattern A

**Request**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**Response**

```json
{
  "command": "desc.skewness",
  "result": {
    "skewness": 0.8184875533567996
  },
  "status": "ok"
}
```

---

### POST /api/desc/kurtosis

Computes the excess kurtosis of the data distribution (Type 2, unbiased estimator G2). A value of 0 corresponds to a normal distribution.

**Input**: Pattern A

**Request**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**Response**

```json
{
  "command": "desc.kurtosis",
  "result": {
    "kurtosis": 0.940625
  },
  "status": "ok"
}
```

---

### POST /api/desc/gmean

Computes the geometric mean. All data values must be positive.

**Input**: Pattern A

**Request**

```json
{
  "data": [1, 2, 4, 8]
}
```

**Response**

```json
{
  "command": "desc.gmean",
  "result": {
    "gmean": 2.82842712474619
  },
  "status": "ok"
}
```

---

### POST /api/desc/hmean

Computes the harmonic mean. All data values must be positive and non-zero.

**Input**: Pattern A

**Request**

```json
{
  "data": [1, 2, 4, 8]
}
```

**Response**

```json
{
  "command": "desc.hmean",
  "result": {
    "hmean": 2.1333333333333333
  },
  "status": "ok"
}
```

---

### POST /api/desc/trimmed-mean

Computes the trimmed mean by removing a fraction of data from both ends.

**Input**: Pattern A + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.trim` | number | No | `0.1` | Fraction to trim from each end (must be in [0.0, 0.5)) |

**Request (default trim = 0.1)**

```json
{
  "data": [1, 2, 3, 4, 5, 6, 7, 8, 9, 100]
}
```

**Response**

```json
{
  "command": "desc.trimmed-mean",
  "result": {
    "trim": 0.1,
    "trimmed_mean": 5.5
  },
  "status": "ok"
}
```

**Request (trim = 0.2)**

```json
{
  "data": [1, 2, 3, 4, 5, 6, 7, 8, 9, 100],
  "options": { "trim": 0.2 }
}
```

**Response**

```json
{
  "status": "ok",
  "command": "desc.trimmed-mean",
  "result": {
    "trimmed_mean": 5.5,
    "trim": 0.2
  }
}
```

---

### POST /api/desc/mode

Computes the mode(s) of the data. Returns an array since data may be multimodal.

**Input**: Pattern A

**Request**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**Response**

```json
{
  "command": "desc.mode",
  "result": {
    "modes": [
      4.0
    ]
  },
  "status": "ok"
}
```

---

### POST /api/desc/range

Computes the range (max - min) of the data.

**Input**: Pattern A

**Request**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**Response**

```json
{
  "command": "desc.range",
  "result": {
    "range": 7.0
  },
  "status": "ok"
}
```

---

### POST /api/desc/iqr

Computes the interquartile range (Q3 - Q1).

**Input**: Pattern A

**Request**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**Response**

```json
{
  "command": "desc.iqr",
  "result": {
    "iqr": 1.5
  },
  "status": "ok"
}
```

---

### POST /api/desc/cv

Computes the coefficient of variation (ratio of sample standard deviation to mean).

**Input**: Pattern A

**Request**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**Response**

```json
{
  "command": "desc.cv",
  "result": {
    "cv": 0.427617987059879
  },
  "status": "ok"
}
```

---

### POST /api/desc/five-number

Computes the five-number summary: minimum, Q1, median, Q3, and maximum.

**Input**: Pattern A

**Request**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**Response**

```json
{
  "command": "desc.five-number",
  "result": {
    "max": 9.0,
    "median": 4.5,
    "min": 2.0,
    "q1": 4.0,
    "q3": 5.5
  },
  "status": "ok"
}
```

---

### POST /api/desc/freq

Computes a frequency distribution table.

**Input**: Pattern A

**Request**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**Response**

```json
{
  "command": "desc.freq",
  "result": {
    "entries": [
      {
        "count": 1,
        "cumulative_count": 1,
        "cumulative_relative_frequency": 0.125,
        "relative_frequency": 0.125,
        "value": 2.0
      },
      {
        "count": 3,
        "cumulative_count": 4,
        "cumulative_relative_frequency": 0.5,
        "relative_frequency": 0.375,
        "value": 4.0
      },
      {
        "count": 2,
        "cumulative_count": 6,
        "cumulative_relative_frequency": 0.75,
        "relative_frequency": 0.25,
        "value": 5.0
      },
      {
        "count": 1,
        "cumulative_count": 7,
        "cumulative_relative_frequency": 0.875,
        "relative_frequency": 0.125,
        "value": 7.0
      },
      {
        "count": 1,
        "cumulative_count": 8,
        "cumulative_relative_frequency": 1.0,
        "relative_frequency": 0.125,
        "value": 9.0
      }
    ],
    "total_count": 8
  },
  "status": "ok"
}
```

---

### POST /api/desc/se

Computes the standard error of the mean. Requires at least 2 data points.

**Input**: Pattern A

**Request**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**Response**

```json
{
  "command": "desc.se",
  "result": {
    "se": 0.7559289460184544
  },
  "status": "ok"
}
```

---

### POST /api/desc/zscore

Computes the z-score for each data point. Requires at least 2 data points and a non-zero standard deviation.

**Input**: Pattern A

**Request**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**Response**

```json
{
  "command": "desc.zscore",
  "result": {
    "mean": 5.0,
    "sd": 2.138089935299395,
    "zscores": [
      -1.403121520040228,
      -0.46770717334674267,
      -0.46770717334674267,
      -0.46770717334674267,
      0.0,
      0.0,
      0.9354143466934853,
      1.8708286933869707
    ]
  },
  "status": "ok"
}
```

---

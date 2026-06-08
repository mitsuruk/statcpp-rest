← [API Reference](../API_REFERENCE.md)

## corr — Correlation & Covariance

> All corr endpoints accept **Pattern B** (two-sample data) or **Pattern F** (CSV file input with two columns).

---

### POST /api/corr/pearson

Computes the Pearson product-moment correlation coefficient.

**Input**: Pattern B

**Request**

```json
{
  "data1": [1, 2, 3, 4, 5],
  "data2": [2, 4, 5, 4, 5]
}
```

**Response**

```json
{
  "command": "corr.pearson",
  "result": {
    "pearson": 0.7745966692414834
  },
  "status": "ok"
}
```

---

### POST /api/corr/spearman

Computes Spearman's rank correlation coefficient.

**Input**: Pattern B

**Request**

```json
{
  "data1": [1, 2, 3, 4, 5],
  "data2": [2, 4, 5, 4, 5]
}
```

**Response**

```json
{
  "command": "corr.spearman",
  "result": {
    "spearman": 0.7378647873726218
  },
  "status": "ok"
}
```

---

### POST /api/corr/kendall

Computes Kendall's rank correlation coefficient (tau-b).

**Input**: Pattern B

**Request**

```json
{
  "data1": [1, 2, 3, 4, 5],
  "data2": [2, 4, 5, 4, 5]
}
```

**Response**

```json
{
  "command": "corr.kendall",
  "result": {
    "kendall": 0.6708203932499369
  },
  "status": "ok"
}
```

---

### POST /api/corr/cov

Computes the covariance between two variables.

**Input**: Pattern B + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.population` | boolean | No | `false` | Use population covariance (divides by n) |

**Request (sample covariance, default)**

```json
{
  "data1": [1, 2, 3, 4, 5],
  "data2": [2, 4, 5, 4, 5]
}
```

**Response**

```json
{
  "command": "corr.cov",
  "result": {
    "cov": 1.5,
    "population": false
  },
  "status": "ok"
}
```

**Request (population covariance)**

```json
{
  "data1": [1, 2, 3, 4, 5],
  "data2": [2, 4, 5, 4, 5],
  "options": { "population": true }
}
```

**Response**

```json
{
  "status": "ok",
  "command": "corr.cov",
  "result": {
    "cov": 1.2,
    "population": true
  }
}
```

---

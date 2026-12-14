← [API Reference](../API_REFERENCE.md)

## effect — Effect Sizes

---

### POST /api/effect/cohens-d

Computes Cohen's d (standardized mean difference).

**Input**: Pattern A (one-sample) or Pattern B (two-sample) + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.mu` | number | No | `0.0` | Population mean under null (one-sample) |
| `options.sigma` | number | No | — | Known population SD (one-sample) |

**Request (one-sample)**

```json
{
  "data": [105, 110, 98, 112, 107, 103],
  "options": { "mu": 100 }
}
```

**Response**

```json
{
  "command": "effect.cohens-d",
  "result": {
    "d": 1.1582040865445424,
    "interpretation": "large",
    "mu": 100.0,
    "type": "one-sample"
  },
  "status": "ok"
}
```

**Request (two-sample)**

```json
{
  "data1": [23, 25, 28, 30, 22],
  "data2": [18, 20, 22, 19, 21]
}
```

**Response**

```json
{
  "command": "effect.cohens-d",
  "result": {
    "d": 2.1318835653552672,
    "interpretation": "large",
    "type": "two-sample"
  },
  "status": "ok"
}
```

---

### POST /api/effect/hedges-g

Computes Hedges' g (bias-corrected Cohen's d).

**Input**: Pattern A (one-sample) or Pattern B (two-sample) + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.mu` | number | No | `0.0` | Population mean under null (one-sample) |

**Request (two-sample)**

```json
{
  "data1": [23, 25, 28, 30, 22],
  "data2": [18, 20, 22, 19, 21]
}
```

**Response**

```json
{
  "command": "effect.hedges-g",
  "result": {
    "g": 1.925572252578951,
    "interpretation": "large",
    "type": "two-sample"
  },
  "status": "ok"
}
```

---

### POST /api/effect/glass-delta

Computes Glass's delta (uses control group SD as denominator).

**Input**: Pattern B

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `data1` | number[] | Yes | — | Control group |
| `data2` | number[] | Yes | — | Treatment group |

**Request**

```json
{
  "data1": [20, 22, 19, 21, 23],
  "data2": [28, 30, 27, 29, 31]
}
```

**Response**

```json
{
  "command": "effect.glass-delta",
  "result": {
    "delta": 5.059644256269407,
    "interpretation": "large"
  },
  "status": "ok"
}
```

---

### POST /api/effect/cohens-h

Computes Cohen's h (arcsine transformation of proportion difference).

**Input**: Pattern G

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `p1` | number | Yes | — | First proportion (0 to 1) |
| `p2` | number | Yes | — | Second proportion (0 to 1) |

**Request**

```json
{
  "p1": 0.65,
  "p2": 0.45
}
```

**Response**

```json
{
  "command": "effect.cohens-h",
  "result": {
    "h": 0.40486007517695755,
    "p1": 0.65,
    "p2": 0.45
  },
  "status": "ok"
}
```

---

### POST /api/effect/odds-ratio

Computes the odds ratio from a 2x2 contingency table.

**Input**: Pattern G

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `a` | number | Yes | — | Group 1, Event |
| `b` | number | Yes | — | Group 1, No Event |
| `c` | number | Yes | — | Group 2, Event |
| `d` | number | Yes | — | Group 2, No Event |

**Request**

```json
{
  "a": 30, "b": 70, "c": 20, "d": 80
}
```

**Response**

```json
{
  "command": "effect.odds-ratio",
  "result": {
    "a": 30.0,
    "b": 70.0,
    "c": 20.0,
    "d": 80.0,
    "odds_ratio": 1.7142857142857142
  },
  "status": "ok"
}
```

---

### POST /api/effect/risk-ratio

Computes the risk ratio (relative risk) from a 2x2 contingency table.

**Input**: Pattern G

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `a` | number | Yes | — | Group 1, Event |
| `b` | number | Yes | — | Group 1, No Event |
| `c` | number | Yes | — | Group 2, Event |
| `d` | number | Yes | — | Group 2, No Event |

**Request**

```json
{
  "a": 30, "b": 70, "c": 20, "d": 80
}
```

**Response**

```json
{
  "command": "effect.risk-ratio",
  "result": {
    "a": 30.0,
    "b": 70.0,
    "c": 20.0,
    "d": 80.0,
    "risk_ratio": 1.4999999999999998
  },
  "status": "ok"
}
```

---

### POST /api/effect/eta-squared

Computes eta-squared (proportion of variance explained). Optionally computes omega-squared when `ms_error` and `df_effect` are provided.

**Input**: Pattern G

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `ss_effect` | number | Yes | — | Sum of squares for the effect |
| `ss_total` | number | Yes | — | Total sum of squares |
| `ms_error` | number | No | — | Mean square error (for omega-squared) |
| `df_effect` | number | No | — | Degrees of freedom for the effect (for omega-squared) |

**Request (eta-squared only)**

```json
{
  "ss_effect": 150.0,
  "ss_total": 500.0
}
```

**Response**

```json
{
  "command": "effect.eta-squared",
  "result": {
    "eta_squared": 0.3,
    "interpretation": "large"
  },
  "status": "ok"
}
```

**Request (with omega-squared)**

```json
{
  "ss_effect": 150.0,
  "ss_total": 500.0,
  "ms_error": 25.0,
  "df_effect": 2
}
```

**Response**

```json
{
  "command": "effect.eta-squared",
  "result": {
    "eta_squared": 0.3,
    "interpretation": "large",
    "omega_squared": 0.19047619047619047
  },
  "status": "ok"
}
```

---

← [API Reference](../API_REFERENCE.md)

## reg — Regression Analysis

---

### POST /api/reg/simple

Performs simple (univariate) linear regression.

**Input**: Pattern B

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `data1` | number[] | Yes | — | Predictor variable (x) |
| `data2` | number[] | Yes | — | Response variable (y) |

**Request**

```json
{
  "data1": [1, 2, 3, 4, 5, 6, 7],
  "data2": [2.1, 4.0, 5.8, 8.2, 9.8, 12.1, 14.0]
}
```

**Response**

```json
{
  "command": "reg.simple",
  "result": {
    "adj_r_squared": 0.998500345189087,
    "df_regression": 1.0,
    "df_residual": 5.0,
    "f_p_value": 1.875417367185812e-08,
    "f_statistic": 3995.9207161128556,
    "intercept": 0.014285714285713347,
    "intercept_p": 0.9233665886748099,
    "intercept_se": 0.14124085666631706,
    "intercept_t": 0.10114434748483217,
    "r_squared": 0.9987502876575726,
    "residual_se": 0.1671184353342538,
    "slope": 1.9964285714285717,
    "slope_p": 1.8754173671858053e-08,
    "slope_se": 0.031582415670618924,
    "slope_t": 63.21329540621069,
    "ss_regression": 111.60035714285716,
    "ss_residual": 0.13964285714284586,
    "ss_total": 111.74000000000001
  },
  "status": "ok"
}
```

---

### POST /api/reg/multiple

Performs multiple linear regression.

**Input**: Pattern H

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `X` | number[][] | Yes | — | Predictor matrix (n x p) |
| `y` | number[] | Yes | — | Response variable |

**Request**

```json
{
  "X": [[1, 5], [2, 4], [3, 6], [4, 7], [5, 8], [6, 5], [7, 9], [8, 10]],
  "y": [10, 14, 18, 24, 27, 22, 32, 38]
}
```

**Response**

```json
{
  "command": "reg.multiple",
  "result": {
    "adj_r_squared": 0.9716151740252946,
    "coefficient_se": [
      2.0694175774927532,
      0.398376716432388,
      0.4600058089422365
    ],
    "coefficients": [
      -0.4066390041493424,
      2.179460580912867,
      2.0331950207468803
    ],
    "df_regression": 2.0,
    "df_residual": 5.0,
    "f_p_value": 5.853228797885321e-05,
    "f_statistic": 120.80531824006837,
    "p_values": [
      0.8519566245805378,
      0.002779107266115844,
      0.0068924074836813065
    ],
    "r_squared": 0.9797251243037819,
    "residual_se": 1.5583398976200673,
    "ss_regression": 586.7328838174274,
    "ss_residual": 12.142116182572611,
    "ss_total": 598.875,
    "t_statistics": [
      -0.19649925108011043,
      5.470853318012029,
      4.419933360020223
    ]
  },
  "status": "ok"
}
```

> **Note**: The first element of `coefficients` is the intercept; subsequent elements correspond to each column of `X`.

---

### POST /api/reg/predict

Generates a predicted value for a new observation. For simple regression, optionally returns prediction and confidence intervals.

**Input**: Pattern B + `x_new` (simple) or Pattern H + `x_new` (multiple) + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `x_new` | number or number[] | Yes | — | New predictor value(s) |
| `options.interval` | boolean | No | `false` | Return intervals (simple only) |
| `options.confidence` | number | No | `0.95` | Confidence level for intervals |

**Request (simple, with intervals)**

```json
{
  "data1": [1, 2, 3, 4, 5],
  "data2": [2.1, 4.0, 5.8, 8.2, 9.8],
  "x_new": 6,
  "options": { "interval": true, "confidence": 0.95 }
}
```

**Response**

```json
{
  "command": "reg.predict",
  "result": {
    "confidence_interval_mean": {
      "lower": 11.215080050270593,
      "se_prediction": 0.20264912204761057,
      "upper": 12.504919949729405
    },
    "prediction": 11.86,
    "prediction_interval": {
      "lower": 10.968915034520554,
      "se_prediction": 0.28000000000000236,
      "upper": 12.751084965479444
    }
  },
  "status": "ok"
}
```

**Request (multiple)**

```json
{
  "X": [[1, 5], [2, 4], [3, 6], [4, 7], [5, 8], [6, 5], [7, 9], [8, 10]],
  "y": [10, 14, 18, 24, 27, 22, 32, 38],
  "x_new": [9, 11]
}
```

**Response**

```json
{
  "command": "reg.predict",
  "result": {
    "prediction": 41.57365145228214
  },
  "status": "ok"
}
```

---

### POST /api/reg/residuals

Computes residual diagnostics for a fitted regression model.

**Input**: Pattern B (simple) or Pattern H (multiple)

**Request (simple)**

```json
{
  "data1": [1, 2, 3, 4, 5],
  "data2": [2.1, 4.0, 5.8, 8.2, 9.8]
}
```

**Response**

```json
{
  "command": "reg.residuals",
  "result": {
    "cooks_distance": [
      0.08035714285714526,
      0.0032798833819240036,
      0.13560267857142583,
      0.5543002915451795,
      0.502232142857131
    ],
    "durbin_watson": 3.1464285714285714,
    "hat_values": [
      0.6000000000000001,
      0.30000000000000004,
      0.2,
      0.30000000000000004,
      0.6000000000000001
    ],
    "residuals": [
      0.040000000000000924,
      -0.019999999999999574,
      -0.17999999999999972,
      0.2599999999999998,
      -0.09999999999999964
    ],
    "standardized_residuals": [
      0.2070196678027093,
      -0.10350983390135005,
      -0.9315885051121688,
      1.3456278407175783,
      -0.5175491695067594
    ],
    "studentized_residuals": [
      0.32732683535399343,
      -0.12371791482634469,
      -1.0415476122441099,
      1.6083328927425138,
      -0.8183170883849618
    ]
  },
  "status": "ok"
}
```

> **Note**: `standardized_residuals` = e_i / s (residual SE). `studentized_residuals` = e_i / (s * sqrt(1 - h_ii)) (internally studentized). Cook's distance uses the formula (e_i/s)^2 * h_ii / (p * (1 - h_ii)).

---

### POST /api/reg/vif

Computes the Variance Inflation Factor (VIF) for each predictor. VIF > 5-10 indicates problematic multicollinearity.

**Input**: Pattern H (X only)

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `X` | number[][] | Yes | — | Predictor matrix (n x p) |

**Request**

```json
{
  "X": [
    [1, 5, 2], [2, 4, 3], [3, 6, 5],
    [4, 7, 4], [5, 8, 6], [6, 5, 7],
    [7, 9, 8], [8, 10, 9]
  ]
}
```

**Response**

```json
{
  "command": "reg.vif",
  "result": {
    "vif": [
      23.867158671586665,
      2.756457564575645,
      21.343173431734293
    ]
  },
  "status": "ok"
}
```

---

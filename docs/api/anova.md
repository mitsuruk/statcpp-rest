← [API Reference](../API_REFERENCE.md)

## anova — Analysis of Variance

---

### POST /api/anova/oneway

Performs a one-way (single-factor) ANOVA.

**Input**: Pattern C

**Request**

```json
{
  "groups": [
    [23, 25, 28, 30, 22],
    [18, 20, 22, 19, 21],
    [30, 32, 35, 33, 31]
  ]
}
```

**Response**

```json
{
  "command": "anova.oneway",
  "result": {
    "between": {
      "df": 2.0,
      "f_statistic": 31.965714285714302,
      "ms": 186.46666666666675,
      "p_value": 1.5579662728359978e-05,
      "source": "Between Groups",
      "ss": 372.9333333333335
    },
    "df_total": 14.0,
    "grand_mean": 25.933333333333334,
    "group_means": [
      25.6,
      20.0,
      32.2
    ],
    "group_sizes": [
      5,
      5,
      5
    ],
    "n_groups": 3,
    "n_total": 15,
    "ss_total": 442.9333333333335,
    "within": {
      "df": 12.0,
      "f_statistic": 0.0,
      "ms": 5.833333333333333,
      "p_value": 0.0,
      "source": "Within Groups",
      "ss": 70.0
    }
  },
  "status": "ok"
}
```

---

### POST /api/anova/posthoc-tukey

Performs Tukey's Honestly Significant Difference (HSD) post-hoc test.

**Input**: Pattern C + options

| Field | Type | Required | Default | Description |
| --- | --- | --- | --- | --- |
| `options.alpha` | number | No | `0.05` | Significance level |

> **Note**: Groups are 0-indexed. The comparison direction is (group_i - group_j) where i < j. This may differ from R's `TukeyHSD()` which uses the reverse direction.

**Request**

```json
{
  "groups": [
    [23, 25, 28, 30, 22],
    [18, 20, 22, 19, 21],
    [30, 32, 35, 33, 31]
  ],
  "options": { "alpha": 0.05 }
}
```

**Response**

```json
{
  "command": "anova.posthoc-tukey",
  "result": {
    "alpha": 0.05,
    "comparisons": [
      {
        "group1": 0,
        "group2": 1,
        "lower": 1.5247730021685904,
        "mean_diff": 5.600000000000001,
        "p_value": 0.0083903372342512,
        "se": 1.0801234497346435,
        "significant": true,
        "statistic": 5.184592558726289,
        "upper": 9.675226997831412
      },
      {
        "group1": 0,
        "group2": 2,
        "lower": -10.675226997831412,
        "mean_diff": -6.600000000000001,
        "p_value": 0.0026427643668766043,
        "se": 1.0801234497346435,
        "significant": true,
        "statistic": 6.1104126584988405,
        "upper": -2.5247730021685904
      },
      {
        "group1": 1,
        "group2": 2,
        "lower": -16.275226997831414,
        "mean_diff": -12.200000000000003,
        "p_value": 1.0634863406244754e-05,
        "se": 1.0801234497346435,
        "significant": true,
        "statistic": 11.29500521722513,
        "upper": -8.124773002168592
      }
    ],
    "df_error": 12.0,
    "method": "Tukey HSD",
    "mse": 5.833333333333333
  },
  "status": "ok"
}
```

---

← [API リファレンス](../API_REFERENCE-ja.md)

## ci — 信頼区間

---

### POST /api/ci/mean

母平均の信頼区間を計算します. デフォルトでは t 分布を使用しますが, 母標準偏差 (`sigma`) が指定された場合は z 分布に切り替わります.

**入力**: Pattern A + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.confidence` | number | No | `0.95` | 信頼水準 (0 ~ 1) |
| `options.sigma` | number | No | — | 既知の母 SD; 指定時は z 法を使用 |

**リクエスト (t 法)**

```json
{
  "data": [23, 25, 28, 30, 22, 27],
  "options": { "confidence": 0.95 }
}
```

**レスポンス**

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

**リクエスト (z 法)**

```json
{
  "data": [23, 25, 28, 30, 22, 27],
  "options": { "confidence": 0.95, "sigma": 3.0 }
}
```

**レスポンス**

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

Wilson スコア法を用いて母比率の信頼区間を計算します.

**入力**: Pattern G + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `successes` | integer | Yes | — | 成功数 |
| `trials` | integer | Yes | — | 試行数 |
| `options.confidence` | number | No | `0.95` | 信頼水準 |

**リクエスト**

```json
{
  "successes": 45,
  "trials": 100,
  "options": { "confidence": 0.95 }
}
```

**レスポンス**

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

2 つの母平均の差の信頼区間を計算します.

**入力**: Pattern B + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.confidence` | number | No | `0.95` | 信頼水準 |
| `options.welch` | boolean | No | `false` | Welch 法を使用する (等分散を仮定しない) |

**リクエスト**

```json
{
  "data1": [23, 25, 28, 30, 22],
  "data2": [18, 20, 22, 19, 21],
  "options": { "confidence": 0.95 }
}
```

**レスポンス**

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

カイ二乗分布を用いて母分散の信頼区間を計算します.

**入力**: Pattern A + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.confidence` | number | No | `0.95` | 信頼水準 |

**リクエスト**

```json
{
  "data": [23, 25, 28, 30, 22, 27],
  "options": { "confidence": 0.95 }
}
```

**レスポンス**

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

所望の誤差限界に対する必要標本サイズを計算します.

**入力**: options のみ (データ配列なし)

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.type` | string | No | `"proportion"` | `"proportion"` または `"mean"` |
| `options.moe` | number | **Yes** | — | 所望の誤差限界 |
| `options.confidence` | number | No | `0.95` | 信頼水準 |
| `options.p_estimate` | number | No | `0.5` | 推定比率 (proportion タイプのみ) |
| `options.sigma` | number | 条件付き | — | 母 SD (mean タイプでは**必須**) |

**リクエスト (proportion)**

```json
{
  "options": { "type": "proportion", "moe": 0.03, "confidence": 0.95 }
}
```

**レスポンス**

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

**リクエスト (mean)**

```json
{
  "options": { "type": "mean", "moe": 2.0, "sigma": 10.0, "confidence": 0.95 }
}
```

**レスポンス**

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

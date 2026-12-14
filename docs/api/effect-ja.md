← [API リファレンス](../API_REFERENCE-ja.md)

## effect — 効果量

---

### POST /api/effect/cohens-d

Cohen's d (標準化平均差) を計算します.

**入力**: Pattern A (1 標本) または Pattern B (2 標本) + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.mu` | number | No | `0.0` | 帰無仮説の母平均 (1 標本) |
| `options.sigma` | number | No | — | 既知の母 SD (1 標本) |

**リクエスト (1 標本)**

```json
{
  "data": [105, 110, 98, 112, 107, 103],
  "options": { "mu": 100 }
}
```

**レスポンス**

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

**リクエスト (2 標本)**

```json
{
  "data1": [23, 25, 28, 30, 22],
  "data2": [18, 20, 22, 19, 21]
}
```

**レスポンス**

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

Hedges' g (バイアス補正済み Cohen's d) を計算します.

**入力**: Pattern A (1 標本) または Pattern B (2 標本) + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.mu` | number | No | `0.0` | 帰無仮説の母平均 (1 標本) |

**リクエスト (2 標本)**

```json
{
  "data1": [23, 25, 28, 30, 22],
  "data2": [18, 20, 22, 19, 21]
}
```

**レスポンス**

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

Glass's delta (対照群の SD を分母に使用) を計算します.

**入力**: Pattern B

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `data1` | number[] | Yes | — | 対照群 |
| `data2` | number[] | Yes | — | 処理群 |

**リクエスト**

```json
{
  "data1": [20, 22, 19, 21, 23],
  "data2": [28, 30, 27, 29, 31]
}
```

**レスポンス**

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

Cohen's h (比率の差の逆正弦変換) を計算します.

**入力**: Pattern G

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `p1` | number | Yes | — | 第 1 の比率 (0 ~ 1) |
| `p2` | number | Yes | — | 第 2 の比率 (0 ~ 1) |

**リクエスト**

```json
{
  "p1": 0.65,
  "p2": 0.45
}
```

**レスポンス**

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

2x2 分割表からオッズ比を計算します.

**入力**: Pattern G

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `a` | number | Yes | — | 群 1, イベントあり |
| `b` | number | Yes | — | 群 1, イベントなし |
| `c` | number | Yes | — | 群 2, イベントあり |
| `d` | number | Yes | — | 群 2, イベントなし |

**リクエスト**

```json
{
  "a": 30, "b": 70, "c": 20, "d": 80
}
```

**レスポンス**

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

2x2 分割表からリスク比 (相対リスク) を計算します.

**入力**: Pattern G

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `a` | number | Yes | — | 群 1, イベントあり |
| `b` | number | Yes | — | 群 1, イベントなし |
| `c` | number | Yes | — | 群 2, イベントあり |
| `d` | number | Yes | — | 群 2, イベントなし |

**リクエスト**

```json
{
  "a": 30, "b": 70, "c": 20, "d": 80
}
```

**レスポンス**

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

イータ二乗 (分散の説明割合) を計算します. `ms_error` と `df_effect` が指定された場合はオメガ二乗も計算します.

**入力**: Pattern G

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `ss_effect` | number | Yes | — | 効果の平方和 |
| `ss_total` | number | Yes | — | 全平方和 |
| `ms_error` | number | No | — | 誤差平均平方 (オメガ二乗用) |
| `df_effect` | number | No | — | 効果の自由度 (オメガ二乗用) |

**リクエスト (イータ二乗のみ)**

```json
{
  "ss_effect": 150.0,
  "ss_total": 500.0
}
```

**レスポンス**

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

**リクエスト (オメガ二乗付き)**

```json
{
  "ss_effect": 150.0,
  "ss_total": 500.0,
  "ms_error": 25.0,
  "df_effect": 2
}
```

**レスポンス**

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

← [API リファレンス](../API_REFERENCE-ja.md)

## test — 統計検定

> **共通オプション:** `options.alternative` は方向性検定のために `"two-sided"` (デフォルト), `"less"`, `"greater"` を受け付けます.

---

### POST /api/test/t

t 検定を実行します (1 標本, 2 標本, 対応あり).

**入力**: Pattern A または Pattern B + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.type` | string | No | `"one-sample"` | `"one-sample"`, `"two-sample"`, `"paired"` |
| `options.mu` | number | No | `0.0` | 帰無仮説の平均 (1 標本のみ) |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

**リクエスト (1 標本)**

```json
{
  "data": [2.1, 2.5, 2.3, 2.8, 2.0],
  "options": { "mu": 2.0 }
}
```

**リクエスト (2 標本)**

```json
{
  "data1": [5.1, 4.9, 5.3, 5.0, 5.2],
  "data2": [4.2, 4.0, 4.5, 4.1, 4.3],
  "options": { "type": "two-sample" }
}
```

**リクエスト (対応あり)**

```json
{
  "data1": [85, 90, 78, 92, 88],
  "data2": [80, 85, 75, 88, 82],
  "options": { "type": "paired" }
}
```

**レスポンス**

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

等分散を仮定しない 2 つの独立標本に対して Welch の t 検定を実行します.

**入力**: Pattern B + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

**リクエスト**

```json
{
  "data1": [5.1, 4.9, 5.3, 5.0, 5.2],
  "data2": [4.2, 4.0, 4.5, 4.1, 4.3]
}
```

**レスポンス**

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

既知の母標準偏差を持つ母平均に対する z 検定を実行します.

**入力**: Pattern A + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.sigma` | number | **Yes** | — | 既知の母標準偏差 |
| `options.mu` | number | No | `0.0` | 帰無仮説の母平均 |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

**リクエスト**

```json
{
  "data": [52, 48, 55, 51, 49, 53, 50],
  "options": { "sigma": 5.0, "mu": 50.0 }
}
```

**レスポンス**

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

1 標本比率の z 検定を実行します.

**入力**: Pattern G + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `successes` | integer | Yes | — | 成功数 |
| `trials` | integer | Yes | — | 試行数 |
| `options.p0` | number | **Yes** | — | 帰無仮説の比率 |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

**リクエスト**

```json
{
  "successes": 58,
  "trials": 100,
  "options": { "p0": 0.5 }
}
```

**レスポンス**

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

2 つの比率を比較する 2 標本比率の z 検定を実行します.

**入力**: 直接パラメータ + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `successes1` | integer | Yes | — | 標本 1 の成功数 |
| `trials1` | integer | Yes | — | 標本 1 の試行数 |
| `successes2` | integer | Yes | — | 標本 2 の成功数 |
| `trials2` | integer | Yes | — | 標本 2 の試行数 |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

**リクエスト**

```json
{
  "successes1": 45,
  "trials1": 100,
  "successes2": 35,
  "trials2": 100
}
```

**レスポンス**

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

2 つの独立標本の分散を比較する F 検定を実行します.

**入力**: Pattern B + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

**リクエスト**

```json
{
  "data1": [5.1, 4.9, 5.3, 5.0, 5.2, 4.8],
  "data2": [3.8, 5.2, 2.9, 4.7, 6.1, 3.5]
}
```

**レスポンス**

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

Shapiro-Wilk 正規性検定を実行します.

**入力**: Pattern A (n >= 3)

**リクエスト**

```json
{
  "data": [0.12, -0.34, 1.23, 0.88, -0.15, 0.67, 0.45, 1.01]
}
```

**レスポンス**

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

Lilliefors 正規性検定 (推定パラメータを用いた Kolmogorov-Smirnov 検定) を実行します.

**入力**: Pattern A (n >= 4)

**リクエスト**

```json
{
  "data": [1.2, 2.3, 1.8, 2.1, 1.5, 2.7, 1.9, 2.4]
}
```

**レスポンス**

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

2 つの独立標本に対する Mann-Whitney U 検定を実行します. 連続性補正なしの正規近似を使用します.

**入力**: Pattern B + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

**リクエスト**

```json
{
  "data1": [12, 15, 14, 10, 13],
  "data2": [8, 9, 11, 7, 10]
}
```

**レスポンス**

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

Wilcoxon 符号順位検定を実行します. 連続性補正ありの正規近似を使用します.

**入力**: Pattern A + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.mu` | number | No | `0.0` | 帰無仮説の中央値 |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

**リクエスト**

```json
{
  "data": [2.1, 3.5, 1.8, 4.2, 2.9, 3.1],
  "options": { "mu": 2.0 }
}
```

**レスポンス**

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

3 つ以上の独立群に対する Kruskal-Wallis H 検定を実行します.

**入力**: Pattern C

**リクエスト**

```json
{
  "groups": [
    [6.1, 5.8, 6.3, 5.9],
    [4.2, 4.5, 4.1, 4.8],
    [5.0, 5.3, 4.9, 5.1]
  ]
}
```

**レスポンス**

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

カイ二乗適合度検定を実行します.

**入力**: `observed` 配列 + 任意の `expected` 配列

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `observed` | number[] | Yes | — | 観測度数 |
| `expected` | number[] | No | 均等 | 期待度数 |

**リクエスト**

```json
{
  "observed": [30, 25, 20, 25],
  "expected": [25, 25, 25, 25]
}
```

**レスポンス**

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

分割表に対するカイ二乗独立性検定を実行します.

**入力**: 2D `table` 配列

**リクエスト**

```json
{
  "table": [
    [40, 10],
    [20, 30]
  ]
}
```

**レスポンス**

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

2x2 分割表に対する Fisher の正確検定を実行します.

**入力**: Pattern D + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `table` | integer[][] | Yes* | — | 2x2 テーブル `[[a, b], [c, d]]` |
| `a`, `b`, `c`, `d` | integer | Yes* | — | 個別セル値 (`table` の代替) |
| `options.alternative` | string | No | `"two-sided"` | `"two-sided"`, `"less"`, `"greater"` |

*`table` または個別の `a`, `b`, `c`, `d` フィールドのいずれかを指定してください.

**リクエスト (table 形式)**

```json
{
  "table": [[8, 2], [1, 5]]
}
```

**レスポンス**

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

> **注意**: Fisher の正確検定では `statistic` フィールドにオッズ比が格納されます.

---

### POST /api/test/levene

群間の分散の等質性に対する Levene の検定を実行します.

**入力**: Pattern C

**リクエスト**

```json
{
  "groups": [
    [5.1, 4.9, 5.3, 5.0, 5.2],
    [3.8, 5.2, 2.9, 4.7, 6.1],
    [4.0, 4.2, 4.1, 3.9, 4.3]
  ]
}
```

**レスポンス**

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

群間の分散の等質性に対する Bartlett の検定を実行します.

**入力**: Pattern C

**リクエスト**

```json
{
  "groups": [
    [5.1, 4.9, 5.3, 5.0, 5.2],
    [3.8, 5.2, 2.9, 4.7, 6.1],
    [4.0, 4.2, 4.1, 3.9, 4.3]
  ]
}
```

**レスポンス**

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

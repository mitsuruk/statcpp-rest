← [API リファレンス](../API_REFERENCE-ja.md)

## desc — 記述統計

> すべての desc エンドポイントは **Pattern A** (データ配列) または **Pattern F** (CSV ファイル入力) を受け付けます. 以下の例では Pattern A を使用しています.

---

### POST /api/desc/summary

指定されたデータの要約統計量を一括計算します.

**入力**: Pattern A

**リクエスト**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**レスポンス**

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

算術平均を計算します.

**入力**: Pattern A

**リクエスト**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**レスポンス**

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

中央値 (ソート済みデータの中央の値) を計算します.

**入力**: Pattern A

**リクエスト**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**レスポンス**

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

標準偏差を計算します. デフォルトでは標本標準偏差 (n-1 で除算) を計算します. 母標準偏差 (n で除算) を計算するには `options.population` を `true` に設定します.

**入力**: Pattern A + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.population` | boolean | No | `false` | 母標準偏差を使用する |

**リクエスト (標本 SD, デフォルト)**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**レスポンス**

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

**リクエスト (母 SD)**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9],
  "options": { "population": true }
}
```

**レスポンス**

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

分散を計算します. デフォルトでは標本分散 (n-1 で除算) を計算します. 母分散 (n で除算) を計算するには `options.population` を `true` に設定します.

**入力**: Pattern A + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.population` | boolean | No | `false` | 母分散を使用する |

**リクエスト (標本分散, デフォルト)**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**レスポンス**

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

**リクエスト (母分散)**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9],
  "options": { "population": true }
}
```

**レスポンス**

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

指定されたパーセンタイルの値を計算します. `options.p` パラメータは必須で, 0.0 から 1.0 の範囲で指定します.

**入力**: Pattern A + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.p` | number | **Yes** | — | 計算するパーセンタイル (0.0 ~ 1.0) |

**リクエスト (25 パーセンタイル)**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9],
  "options": { "p": 0.25 }
}
```

**レスポンス**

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

**リクエスト (90 パーセンタイル)**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9],
  "options": { "p": 0.9 }
}
```

**レスポンス**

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

3 つの四分位数 (Q1, Q2, Q3) を計算します.

**入力**: Pattern A

**リクエスト**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**レスポンス**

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

データ分布の歪度を計算します (Type 2, 不偏推定量 G1).

**入力**: Pattern A

**リクエスト**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**レスポンス**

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

データ分布の超過尖度を計算します (Type 2, 不偏推定量 G2). 値 0 は正規分布に対応します.

**入力**: Pattern A

**リクエスト**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**レスポンス**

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

幾何平均を計算します. すべてのデータ値は正でなければなりません.

**入力**: Pattern A

**リクエスト**

```json
{
  "data": [1, 2, 4, 8]
}
```

**レスポンス**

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

調和平均を計算します. すべてのデータ値は正かつ非ゼロでなければなりません.

**入力**: Pattern A

**リクエスト**

```json
{
  "data": [1, 2, 4, 8]
}
```

**レスポンス**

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

両端から一定割合のデータを除去してトリム平均を計算します.

**入力**: Pattern A + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.trim` | number | No | `0.1` | 各端から除去する割合 ([0.0, 0.5) の範囲) |

**リクエスト (デフォルト trim = 0.1)**

```json
{
  "data": [1, 2, 3, 4, 5, 6, 7, 8, 9, 100]
}
```

**レスポンス**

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

**リクエスト (trim = 0.2)**

```json
{
  "data": [1, 2, 3, 4, 5, 6, 7, 8, 9, 100],
  "options": { "trim": 0.2 }
}
```

**レスポンス**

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

データの最頻値を計算します. データが多峰の場合があるため配列で返します.

**入力**: Pattern A

**リクエスト**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**レスポンス**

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

データの範囲 (最大値 - 最小値) を計算します.

**入力**: Pattern A

**リクエスト**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**レスポンス**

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

四分位範囲 (Q3 - Q1) を計算します.

**入力**: Pattern A

**リクエスト**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**レスポンス**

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

変動係数 (標本標準偏差と平均の比) を計算します.

**入力**: Pattern A

**リクエスト**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**レスポンス**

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

五数要約 (最小値, Q1, 中央値, Q3, 最大値) を計算します.

**入力**: Pattern A

**リクエスト**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**レスポンス**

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

度数分布表を計算します.

**入力**: Pattern A

**リクエスト**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**レスポンス**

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

平均の標準誤差を計算します. 2 個以上のデータ点が必要です.

**入力**: Pattern A

**リクエスト**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**レスポンス**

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

各データ点の z スコアを計算します. 2 個以上のデータ点と非ゼロの標準偏差が必要です.

**入力**: Pattern A

**リクエスト**

```json
{
  "data": [2, 4, 4, 4, 5, 5, 7, 9]
}
```

**レスポンス**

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

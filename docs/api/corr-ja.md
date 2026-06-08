← [API リファレンス](../API_REFERENCE-ja.md)

## corr — 相関・共分散

> すべての corr エンドポイントは **Pattern B** (2 標本データ) または **Pattern F** (2 列の CSV ファイル入力) を受け付けます.

---

### POST /api/corr/pearson

Pearson 積率相関係数を計算します.

**入力**: Pattern B

**リクエスト**

```json
{
  "data1": [1, 2, 3, 4, 5],
  "data2": [2, 4, 5, 4, 5]
}
```

**レスポンス**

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

Spearman 順位相関係数を計算します.

**入力**: Pattern B

**リクエスト**

```json
{
  "data1": [1, 2, 3, 4, 5],
  "data2": [2, 4, 5, 4, 5]
}
```

**レスポンス**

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

Kendall 順位相関係数 (tau-b) を計算します.

**入力**: Pattern B

**リクエスト**

```json
{
  "data1": [1, 2, 3, 4, 5],
  "data2": [2, 4, 5, 4, 5]
}
```

**レスポンス**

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

2 変数間の共分散を計算します.

**入力**: Pattern B + options

| フィールド | 型 | 必須 | デフォルト | 説明 |
| --- | --- | --- | --- | --- |
| `options.population` | boolean | No | `false` | 母共分散を使用する (n で除算) |

**リクエスト (標本共分散, デフォルト)**

```json
{
  "data1": [1, 2, 3, 4, 5],
  "data2": [2, 4, 5, 4, 5]
}
```

**レスポンス**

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

**リクエスト (母共分散)**

```json
{
  "data1": [1, 2, 3, 4, 5],
  "data2": [2, 4, 5, 4, 5],
  "options": { "population": true }
}
```

**レスポンス**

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

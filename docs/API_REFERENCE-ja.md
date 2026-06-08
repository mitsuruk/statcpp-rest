# statcpp-rest API リファレンス

> **[English version](API_REFERENCE.md)**

## 概要

statcpp-rest は 8 カテゴリにわたる 62 の REST API エンドポイントを提供します.

- **Base URL**: `http://127.0.0.1:8080`
- **リクエストボディサイズ上限**: 10 MB
- **Content-Type**: `application/json`

## リクエスト形式

### 入力パターン

各エンドポイントは以下のいずれかの入力パターンを受け付けます:

> 実際に送信する JSON のサンプルは [curl サンプル](#curl-サンプル) を参照してください.

**Pattern A** — 単一データ配列

```json
{ "data": [1.0, 2.0, 3.0] }
```

**Pattern B** — 2 標本データ

```json
{ "data1": [1.0, 2.0], "data2": [3.0, 4.0] }
```

**Pattern C** — グループ配列

```json
{ "groups": [[1, 2, 3], [4, 5, 6], [7, 8, 9]] }
```

**Pattern D** — 2x2 分割表

```json
{ "table": [[10, 5], [3, 20]] }
```

または個別セル指定:

```json
{ "a": 10, "b": 5, "c": 3, "d": 20 }
```

**Pattern E** — p 値配列

```json
{ "p_values": [0.01, 0.05, 0.10] }
```

**Pattern F** — CSV ファイル

```json
{ "file": "/path/to/data.csv", "col": "column_name" }
```

**Pattern G** — 直接パラメータ

```json
{ "successes": 45, "trials": 100 }
```

**Pattern H** — 行列入力 (回帰)

```json
{ "X": [[1, 2], [3, 4], [5, 6]], "y": [1.0, 2.0, 3.0] }
```

> **注意**: `data` (または `data1`) と `file` は排他的です. 両方を指定するとエラーになります.

### オプション

オプションパラメータは `options` オブジェクトで渡します:

```json
{
  "data": [1, 2, 3],
  "options": { "population": true, "confidence": 0.99 }
}
```

## レスポンス形式

### 成功 (HTTP 200)

```json
{
  "command": "desc.mean",
  "result": {
    "mean": 5.0
  },
  "status": "ok"
}
```

### エラー (HTTP 400)

```json
{
  "command": "desc.mean",
  "error": "missing 'data' field",
  "status": "error"
}
```

## curl サンプル

### 算術平均 (desc/mean)

```bash
curl -s -X POST http://127.0.0.1:8080/api/desc/mean \
  -H "Content-Type: application/json" \
  -d '{"data": [2, 4, 4, 4, 5, 5, 7, 9]}' | jq .
```

```json
{
  "command": "desc.mean",
  "result": {
    "mean": 5.0
  },
  "status": "ok"
}
```

### 1 標本 t 検定 (test/t)

```bash
curl -s -X POST http://127.0.0.1:8080/api/test/t \
  -H "Content-Type: application/json" \
  -d '{"data": [2.1, 2.5, 2.3, 2.8, 2.0], "options": {"mu": 2.0}}' | jq .
```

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

### Pearson 相関係数 (corr/pearson)

```bash
curl -s -X POST http://127.0.0.1:8080/api/corr/pearson \
  -H "Content-Type: application/json" \
  -d '{"data1": [1, 2, 3, 4, 5], "data2": [2, 4, 5, 4, 5]}' | jq .
```

```json
{
  "command": "corr.pearson",
  "result": {
    "pearson": 0.7745966692414834
  },
  "status": "ok"
}
```

### エラーケース (data フィールド欠落)

```bash
curl -s -X POST http://127.0.0.1:8080/api/desc/mean \
  -H "Content-Type: application/json" \
  -d '{"values": [1, 2, 3]}' | jq .
```

```json
{
  "command": "desc.mean",
  "error": "missing 'data' field",
  "status": "error"
}
```

## 実装上の注意

- 順序統計量エンドポイント (median, percentile, quartiles, five-number, trimmed-mean, iqr) は内部的に入力データをソートします. 呼び出し側で事前にソートする必要はありません.
- 歪度は Type 2 (不偏推定量 G1) を使用し, 尖度は Type 2 (超過尖度, 不偏推定量 G2) を使用します.
- 分位数補間は type 7 (R のデフォルト) を使用します.
- Mann-Whitney U は連続性補正なしの正規近似を使用します.
- Wilcoxon 符号順位検定は連続性補正ありの正規近似を使用します.

## エンドポイント一覧

| カテゴリ | メソッド | パス | 説明 |
| --- | --- | --- | --- |
| utility | GET | `/` | API 情報 |
| utility | GET | `/health` | ヘルスチェック |
| utility | GET | `/stop` | サーバー停止 (開発用) |
| [desc](api/desc-ja.md) | POST | `/api/desc/summary` | 要約統計量 |
| [desc](api/desc-ja.md) | POST | `/api/desc/mean` | 算術平均 |
| [desc](api/desc-ja.md) | POST | `/api/desc/median` | 中央値 |
| [desc](api/desc-ja.md) | POST | `/api/desc/sd` | 標準偏差 |
| [desc](api/desc-ja.md) | POST | `/api/desc/var` | 分散 |
| [desc](api/desc-ja.md) | POST | `/api/desc/percentile` | パーセンタイル |
| [desc](api/desc-ja.md) | POST | `/api/desc/quartiles` | 四分位数 (Q1, Q2, Q3) |
| [desc](api/desc-ja.md) | POST | `/api/desc/skewness` | 歪度 |
| [desc](api/desc-ja.md) | POST | `/api/desc/kurtosis` | 尖度 |
| [desc](api/desc-ja.md) | POST | `/api/desc/gmean` | 幾何平均 |
| [desc](api/desc-ja.md) | POST | `/api/desc/hmean` | 調和平均 |
| [desc](api/desc-ja.md) | POST | `/api/desc/trimmed-mean` | トリム平均 |
| [desc](api/desc-ja.md) | POST | `/api/desc/mode` | 最頻値 |
| [desc](api/desc-ja.md) | POST | `/api/desc/range` | 範囲 |
| [desc](api/desc-ja.md) | POST | `/api/desc/iqr` | 四分位範囲 |
| [desc](api/desc-ja.md) | POST | `/api/desc/cv` | 変動係数 |
| [desc](api/desc-ja.md) | POST | `/api/desc/five-number` | 五数要約 |
| [desc](api/desc-ja.md) | POST | `/api/desc/freq` | 度数分布表 |
| [desc](api/desc-ja.md) | POST | `/api/desc/se` | 標準誤差 |
| [desc](api/desc-ja.md) | POST | `/api/desc/zscore` | z スコア |
| [test](api/test-ja.md) | POST | `/api/test/t` | t 検定 (1 標本/2 標本/対応あり) |
| [test](api/test-ja.md) | POST | `/api/test/welch` | Welch の t 検定 |
| [test](api/test-ja.md) | POST | `/api/test/z` | z 検定 |
| [test](api/test-ja.md) | POST | `/api/test/z-prop` | 1 標本比率の z 検定 |
| [test](api/test-ja.md) | POST | `/api/test/z-prop2` | 2 標本比率の z 検定 |
| [test](api/test-ja.md) | POST | `/api/test/f` | F 検定 |
| [test](api/test-ja.md) | POST | `/api/test/shapiro` | Shapiro-Wilk 正規性検定 |
| [test](api/test-ja.md) | POST | `/api/test/lilliefors` | Lilliefors 正規性検定 |
| [test](api/test-ja.md) | POST | `/api/test/mann-whitney` | Mann-Whitney U 検定 |
| [test](api/test-ja.md) | POST | `/api/test/wilcoxon` | Wilcoxon 符号順位検定 |
| [test](api/test-ja.md) | POST | `/api/test/kruskal-wallis` | Kruskal-Wallis 検定 |
| [test](api/test-ja.md) | POST | `/api/test/chisq-gof` | カイ二乗適合度検定 |
| [test](api/test-ja.md) | POST | `/api/test/chisq-independence` | カイ二乗独立性検定 |
| [test](api/test-ja.md) | POST | `/api/test/fisher` | Fisher の正確検定 |
| [test](api/test-ja.md) | POST | `/api/test/levene` | Levene の等分散性検定 |
| [test](api/test-ja.md) | POST | `/api/test/bartlett` | Bartlett の等分散性検定 |
| [corr](api/corr-ja.md) | POST | `/api/corr/pearson` | Pearson 相関係数 |
| [corr](api/corr-ja.md) | POST | `/api/corr/spearman` | Spearman 順位相関係数 |
| [corr](api/corr-ja.md) | POST | `/api/corr/kendall` | Kendall 順位相関係数 |
| [corr](api/corr-ja.md) | POST | `/api/corr/cov` | 共分散 |
| [ci](api/ci-ja.md) | POST | `/api/ci/mean` | 母平均の信頼区間 |
| [ci](api/ci-ja.md) | POST | `/api/ci/prop` | 母比率の信頼区間 (Wilson) |
| [ci](api/ci-ja.md) | POST | `/api/ci/diff` | 母平均の差の信頼区間 |
| [ci](api/ci-ja.md) | POST | `/api/ci/var` | 母分散の信頼区間 |
| [ci](api/ci-ja.md) | POST | `/api/ci/sample-size` | 必要標本サイズ |
| [effect](api/effect-ja.md) | POST | `/api/effect/cohens-d` | Cohen's d |
| [effect](api/effect-ja.md) | POST | `/api/effect/hedges-g` | Hedges' g |
| [effect](api/effect-ja.md) | POST | `/api/effect/glass-delta` | Glass's delta |
| [effect](api/effect-ja.md) | POST | `/api/effect/cohens-h` | Cohen's h |
| [effect](api/effect-ja.md) | POST | `/api/effect/odds-ratio` | オッズ比 |
| [effect](api/effect-ja.md) | POST | `/api/effect/risk-ratio` | リスク比 |
| [effect](api/effect-ja.md) | POST | `/api/effect/eta-squared` | イータ二乗 / オメガ二乗 |
| [reg](api/reg-ja.md) | POST | `/api/reg/simple` | 単回帰分析 |
| [reg](api/reg-ja.md) | POST | `/api/reg/multiple` | 重回帰分析 |
| [reg](api/reg-ja.md) | POST | `/api/reg/predict` | 予測 (区間付き) |
| [reg](api/reg-ja.md) | POST | `/api/reg/residuals` | 残差診断 |
| [reg](api/reg-ja.md) | POST | `/api/reg/vif` | VIF (分散拡大係数) |
| [anova](api/anova-ja.md) | POST | `/api/anova/oneway` | 一元配置分散分析 |
| [anova](api/anova-ja.md) | POST | `/api/anova/posthoc-tukey` | Tukey HSD 事後検定 |
| [multiple](api/multiple-ja.md) | POST | `/api/multiple/bonferroni` | Bonferroni 補正 |
| [multiple](api/multiple-ja.md) | POST | `/api/multiple/holm` | Holm 補正 |
| [multiple](api/multiple-ja.md) | POST | `/api/multiple/bh` | Benjamini-Hochberg (FDR) |

---

## ユーティリティ

### GET /

バージョン情報と利用可能なユーティリティエンドポイントを含む API 情報を返します.

**レスポンス**

```json
{
  "name": "statcpp-rest",
  "version": "0.1.0",
  "endpoints": ["GET  /", "GET  /health", "GET  /stop"]
}
```

---

### GET /health

サーバーのヘルスステータスを返します.

**レスポンス**

```json
{
  "status": "ok"
}
```

---

### GET /stop

サーバーを停止します (開発用).

**レスポンス**

```json
{
  "message": "Server is shutting down..."
}
```

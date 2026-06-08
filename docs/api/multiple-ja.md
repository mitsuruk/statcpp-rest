← [API リファレンス](../API_REFERENCE-ja.md)

## multiple — 多重検定補正

複数の仮説検定を同時に実行する際に p 値を調整するエンドポイントです. 3 つのエンドポイントは同じ入力形式とレスポンス構造を共有します.

---

### POST /api/multiple/bonferroni

Bonferroni 補正を適用します. 各 p 値に検定の総数を乗じることで FWER (Family-Wise Error Rate, 族単位の誤り率) を制御します.

**入力**: Pattern E

**リクエスト**

```json
{
  "p_values": [0.01, 0.04, 0.03, 0.005]
}
```

**レスポンス**

```json
{
  "command": "multiple.bonferroni",
  "result": {
    "corrected": [
      0.04,
      0.16,
      0.12,
      0.02
    ],
    "original": [
      0.01,
      0.04,
      0.03,
      0.005
    ]
  },
  "status": "ok"
}
```

---

### POST /api/multiple/holm

Holm (ステップダウン) 補正を適用します. FWER を制御しつつ Bonferroni よりも一様に検出力が高い方法です.

**入力**: Pattern E

**リクエスト**

```json
{
  "p_values": [0.01, 0.04, 0.03, 0.005]
}
```

**レスポンス**

```json
{
  "command": "multiple.holm",
  "result": {
    "corrected": [
      0.03,
      0.06,
      0.06,
      0.02
    ],
    "original": [
      0.01,
      0.04,
      0.03,
      0.005
    ]
  },
  "status": "ok"
}
```

---

### POST /api/multiple/bh

Benjamini-Hochberg (BH) 補正を適用します. FWER 制御よりも保守的でない FDR (False Discovery Rate, 偽発見率) を制御します.

**入力**: Pattern E

**リクエスト**

```json
{
  "p_values": [0.01, 0.04, 0.03, 0.005]
}
```

**レスポンス**

```json
{
  "command": "multiple.bh",
  "result": {
    "corrected": [
      0.02,
      0.04,
      0.04,
      0.02
    ],
    "original": [
      0.01,
      0.04,
      0.03,
      0.005
    ]
  },
  "status": "ok"
}
```

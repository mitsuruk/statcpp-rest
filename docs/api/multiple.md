← [API Reference](../API_REFERENCE.md)

## multiple — Multiple Testing Correction

Endpoints for adjusting p-values when performing multiple simultaneous hypothesis tests. All three endpoints share the same input format and response structure.

---

### POST /api/multiple/bonferroni

Applies the Bonferroni correction. Controls the family-wise error rate (FWER) by multiplying each p-value by the total number of tests.

**Input**: Pattern E

**Request**

```json
{
  "p_values": [0.01, 0.04, 0.03, 0.005]
}
```

**Response**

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

Applies the Holm (step-down) correction. Uniformly more powerful than Bonferroni while controlling the FWER.

**Input**: Pattern E

**Request**

```json
{
  "p_values": [0.01, 0.04, 0.03, 0.005]
}
```

**Response**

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

Applies the Benjamini-Hochberg (BH) correction. Controls the False Discovery Rate (FDR), which is less conservative than FWER control.

**Input**: Pattern E

**Request**

```json
{
  "p_values": [0.01, 0.04, 0.03, 0.005]
}
```

**Response**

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

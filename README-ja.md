# statcpp-rest

[![CI](https://github.com/mitsuruk/statcpp-rest/actions/workflows/ci.yml/badge.svg)](https://github.com/mitsuruk/statcpp-rest/actions/workflows/ci.yml)
[![Docs](https://img.shields.io/badge/docs-online-brightgreen.svg)](https://mitsuruk.github.io/statcpp-rest/)
[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://isocpp.org/)
[![Platform](https://img.shields.io/badge/platform-macOS%20%7C%20Linux-lightgrey.svg)](https://github.com/mitsuruk/statcpp-rest/actions/workflows/ci.yml)
[![Tests](https://img.shields.io/badge/tests-197-brightgreen.svg)](https://github.com/mitsuruk/statcpp-rest/actions/workflows/ci.yml)
[![R Verified](https://img.shields.io/badge/R%20verified-243%20checks-blue.svg)](test/r_validation/)
[![REST API](https://img.shields.io/badge/REST%20API-62%20endpoints-orange.svg)](docs/API_REFERENCE-ja.md)

> [statcpp](https://github.com/mitsuruk/statcpp) C++17 ライブラリを基盤とした, 62 の統計エンドポイントを提供する REST API サーバ.
>
> **[English version](README.md)**

## 特徴

- 8 カテゴリ 62 の REST エンドポイント (記述統計, 仮説検定, 相関, 信頼区間, 効果量, 回帰, 分散分析, 多重検定)
- JSON リクエスト/レスポンス形式
- CSV ファイル入力サポート
- R クロスバリデーション済み: 243/243 テストパス
- 軽量シングルバイナリサーバ (cpp-httplib)

## API リファレンス

全エンドポイントの詳細 (リクエスト/レスポンス例付き) は **[docs/API_REFERENCE-ja.md](docs/API_REFERENCE-ja.md)** を参照してください.

## 必要環境

- C++17 対応コンパイラ (Apple Clang 14+ / GCC 9+ / Clang 10+)
- CMake 3.20+
- 依存ライブラリはビルド時に自動ダウンロード ([依存関係](#依存関係) を参照)

## 依存関係

### ビルド依存

サーババイナリにリンクされるライブラリ. すべて CMake によりビルド時に自動ダウンロードされる.

| ライブラリ | URL | 用途 | ライセンス |
| --- | --- | --- | --- |
| statcpp | [github.com/mitsuruk/statcpp](https://github.com/mitsuruk/statcpp) | 統計計算 (記述統計, 仮説検定, 回帰分析 等) | MIT |
| nlohmann/json | [github.com/nlohmann/json](https://github.com/nlohmann/json) | JSON パース・シリアライズ | MIT |
| cpp-httplib | [github.com/yhirose/cpp-httplib](https://github.com/yhirose/cpp-httplib) | HTTP サーバ (ヘッダオンリー) | MIT |

### テスト依存

テストにのみ使用するツール. サーババイナリにはリンクされない.

| ツール | URL | 用途 | ライセンス |
| --- | --- | --- | --- |
| Google Test | [github.com/google/googletest](https://github.com/google/googletest) | C++ ユニットテストフレームワーク (Layer 1: 197 テスト) | BSD-3-Clause |
| curl | [curl.se](https://curl.se/) | E2E テスト用 HTTP クライアント (Layer 2: 14 テスト) | curl (MIT 互換) |
| jq | [jqlang.github.io/jq](https://jqlang.github.io/jq/) | E2E テストの JSON アサーション | MIT |
| R | [r-project.org](https://www.r-project.org/) | クロスバリデーション用統計計算環境 (Layer 3: 243 テスト) | GPL-2 \| GPL-3 |

## ビルド

```bash
# 構成とビルド (Release)
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build

# ユニットテスト付き
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DGTEST=true
cmake --build build
ctest --test-dir build --output-on-failure
```

## クイックスタート

```bash
# サーバ起動 (デフォルト: ポート 8080, ホスト 127.0.0.1)
./build/statcpp-rest.out

# ポート指定
./build/statcpp-rest.out --port 9090

# 詳細ログ有効
./build/statcpp-rest.out --verbose
```

## CLI オプション

| オプション | デフォルト | 説明 |
| --- | --- | --- |
| `--port PORT` | `8080` | リスニングポート (1-65535) |
| `--verbose` | off | Debug/Warning メッセージを stderr に出力 |
| `--help`, `-h` | — | ヘルプを表示して終了 |

サーバは常に `127.0.0.1` (localhost のみ) にバインドします.

## curl 使用例

```bash
# ヘルスチェック
curl http://127.0.0.1:8080/health

# 算術平均
curl -X POST http://127.0.0.1:8080/api/desc/mean \
  -H "Content-Type: application/json" \
  -d '{"data": [1, 2, 3, 4, 5]}'

# 1 標本 t 検定
curl -X POST http://127.0.0.1:8080/api/test/t \
  -H "Content-Type: application/json" \
  -d '{"data": [2.1, 2.5, 2.3, 2.8, 2.0], "options": {"mu": 2.0}}'

# ピアソン相関係数
curl -X POST http://127.0.0.1:8080/api/corr/pearson \
  -H "Content-Type: application/json" \
  -d '{"data1": [1, 2, 3, 4, 5], "data2": [2, 4, 5, 4, 5]}'

# 単回帰分析
curl -X POST http://127.0.0.1:8080/api/reg/simple \
  -H "Content-Type: application/json" \
  -d '{"data1": [1, 2, 3, 4, 5], "data2": [2.1, 3.9, 6.2, 7.8, 10.1]}'
```

## エンドポイント一覧

| カテゴリ | エンドポイント数 | 説明 |
| --- | --- | --- |
| desc | 20 | 記述統計 (平均, 中央値, 標準偏差, 四分位数, 歪度, 尖度 等) |
| test | 16 | 仮説検定 (t, z, F, カイ二乗, Shapiro-Wilk, Mann-Whitney 等) |
| corr | 4 | 相関・共分散 (Pearson, Spearman, Kendall, 共分散) |
| ci | 5 | 信頼区間 (平均, 比率, 差, 分散, 必要標本サイズ) |
| effect | 7 | 効果量 (Cohen's d, Hedges' g, Glass' delta, オッズ比/リスク比, eta-squared) |
| reg | 5 | 回帰分析 (単回帰, 重回帰, 予測, 残差診断, VIF) |
| anova | 2 | 分散分析 (一元配置 ANOVA, Tukey HSD) |
| multiple | 3 | 多重検定補正 (Bonferroni, Holm, Benjamini-Hochberg) |

## テスト

本プロジェクトは 3 層のテストを備えており, それぞれ異なる目的を持ちます.

| レイヤー | ツール | テスト数 | 目的 |
| --- | --- | --- | --- |
| 1. ユニットテスト | Google Test (C++) | 197 | JSON パース, CSV リーダー, ルートハンドラのロジック検証 |
| 2. E2E テスト | curl + jq (Bash) | 14 | HTTP ステータスコード, エンドポイント到達性, エラーレスポンス |
| 3. R バリデーション | testthat (R) | 243 | R の統計関数との数値的正確性の照合 |

### Layer 1: ユニットテスト (Google Test)

**目的:** サーバを起動せずに内部ロジックをテストする. JSON リクエストのパース, CSV ファイル読み込み, 各ルートハンドラの計算処理を関数レベルで検証する. 全 8 エンドポイントカテゴリの正常系, 境界値, エラー処理をカバー.

**必要環境:** Google Test は本プロジェクトとは別に開発環境に導入すること.

- macOS: `brew install googletest`
- Ubuntu: `sudo apt-get install -y libgtest-dev`

**注意:** `-DGTEST=true` フラグはビルドターゲットをサーババイナリからテストバイナリに切り替える. サーバとテストの切り替え時は, 別のビルドディレクトリを使うかクリーンビルドすること.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DGTEST=true
cmake --build build
ctest --test-dir build --output-on-failure
```

### Layer 2: E2E テスト (curl + jq)

**目的:** サーバをブラックボックスとして HTTP 経由でテストする. 各エンドポイントカテゴリが HTTP 200 と `{"status":"ok"}` を返すこと, エラーケース (不正 JSON, 未知のエンドポイント, 空データ) が正しい HTTP ステータスコード (400, 404) を返すことを検証する.

**必要環境:** `curl`, `jq`.

```bash
./test/e2e_test.sh [PORT]
```

サーバの起動, 14 のスモークテスト (カテゴリごとに 1 つ + エラーケース) の実行, サーバの停止を自動で行う. デフォルトポート: 18080.

### Layer 3: R クロスバリデーション (243 テスト)

**目的:** 全 62 エンドポイントの計算結果を R の統計関数 (`t.test`, `cor.test`, `shapiro.test` 等) と照合し, 数値的な正確性を検証する. statcpp-rest が浮動小数点の許容範囲内で R と同じ値を返すことを保証する.

#### R の必要環境

- R 4.x
- 必要パッケージ: `httr2`, `jsonlite`, `testthat`, `e1071`, `effectsize`, `nortest`

#### R パッケージのインストール

```r
install.packages(c("httr2", "jsonlite", "testthat", "e1071", "effectsize", "nortest"))
```

#### インストール確認

```bash
Rscript -e '
  pkgs <- c("httr2", "jsonlite", "testthat", "e1071", "effectsize", "nortest")
  cat("R", paste0(R.version$major, ".", R.version$minor), "\n")
  for (p in pkgs) cat(p, as.character(packageVersion(p)), "\n")
'
```

期待される出力 (バージョン番号は異なる場合があります):

```text
R 4.4.2
httr2 1.2.2
jsonlite 2.0.0
testthat 3.3.2
e1071 1.7.17
effectsize 1.0.1
nortest 1.0.4
```

#### R バリデーションの実行

```bash
# 一括実行: サーバ起動 → テスト実行 → サーバ停止
./test/r_validation_test.sh [PORT]

# 手動実行:
./build/statcpp-rest.out --port 18080 &
Rscript test/r_validation/run_tests.R 18080
curl http://127.0.0.1:18080/stop
```

## 開発者向けノート

### 順序統計量と内部ソート

statcpp ライブラリの順序統計量関数 (`median`, `percentile`, `quartiles`, `five_number_summary`, `trimmed_mean`, `iqr`) はソート済みデータを前提としています. これは statcpp が巨大データ処理にも使われる汎用ライブラリであることを考慮した設計上の判断です.

**statcpp-rest は全入力データを内部でソートしてから**これらの関数を呼び出します. API 利用者がデータを事前にソートする必要はなく, 入力順序にかかわらず常に正しい結果が返されます.

新しいエンドポイントを追加する際は, 使用する statcpp 関数がソート済みデータを前提とするか確認し, 必要に応じて `std::sort()` を呼び出してください. 詳細は [bug.md](../ビジネスモデル/statRest/bug.md) (BUG-001) を参照.

### デーモン化しない理由

statcpp-rest は設計上フォアグラウンドプロセスとして動作する. デーモン化処理 (`fork`, `setsid`, PID ファイル管理等) は行わない.

**理由:**

- **シンプルさ** — デーモン化は PID ファイル管理, ログリダイレクト, シグナルハンドリング, ダブルフォーク等の複雑さを伴う. localhost 専用の統計計算サーバにはこの複雑さは不要.
- **透明性** — ログがターミナルに直接表示され, デバッグが容易. ターミナルが占有されるため, サーバが動作中であることが常に明確.
- **安全性** — フォアグラウンドプロセスはターミナル終了時に停止するため, 孤立プロセスがリソースやポートを占有し続けるリスクがない.

**バックグラウンド実行** — 永続実行が必要な場合は, サーバ側の実装を変えずに外部ツールで対応する:

```bash
# nohup (ターミナル終了後も動作を継続)
nohup ./build/statcpp-rest.out --port 8080 > /dev/null 2>&1 &

# 停止
curl http://127.0.0.1:8080/stop
```

### デバッグ

`--verbose` を指定すると, リクエストごとのログが stderr に出力される. 各リクエストのメソッド, パス, HTTP ステータスコード, 処理時間が記録される.

```bash
# ターミナルに出力
./build/statcpp-rest.out --verbose

# ファイルに保存
./build/statcpp-rest.out --verbose 2> debug.log

# ターミナルとファイルの両方に出力
./build/statcpp-rest.out --verbose 2>&1 | tee debug.log
```

`--verbose` の出力例:

```text
[2026-03-04 01:29:52] [INFO] statcpp-rest v0.1.0
[2026-03-04 01:29:52] [INFO] Listening on http://127.0.0.1:8080
[2026-03-04 01:29:52] [DEBUG] POST /api/desc/mean -> 200 (0ms)
[2026-03-04 01:29:52] [DEBUG] POST /api/test/t -> 200 (1ms)
[2026-03-04 01:29:52] [DEBUG] POST /api/desc/mean -> 400 (0ms)
```

リクエスト/レスポンスの JSON ボディを確認するには curl を使用する:

```bash
# レスポンス JSON を確認
curl -s -X POST http://127.0.0.1:8080/api/desc/mean \
  -H "Content-Type: application/json" \
  -d '{"data": [1, 2, 3, 4, 5]}' | jq .
```

```json
{
  "command": "desc.mean",
  "result": {
    "mean": 3.0
  },
  "status": "ok"
}
```

```bash
# リクエスト/レスポンスヘッダとボディを確認
curl -v -X POST http://127.0.0.1:8080/api/desc/mean \
  -H "Content-Type: application/json" \
  -d '{"data": [1, 2, 3, 4, 5]}'
```

```text
> POST /api/desc/mean HTTP/1.1
> Host: 127.0.0.1:8080
> User-Agent: curl/8.18.0
> Accept: */*
> Content-Type: application/json
> Content-Length: 25
>
< HTTP/1.1 200 OK
< Content-Type: application/json
< Keep-Alive: timeout=5, max=100
< Content-Length: 81
<
{
  "command": "desc.mean",
  "result": {
    "mean": 3.0
  },
  "status": "ok"
}
```

## ライセンス

[MIT](LICENSE)

### 依存ライブラリ

| ライブラリ | ライセンス |
| --- | --- |
| [statcpp](https://github.com/mitsuruk/statcpp) | MIT License |
| [nlohmann/json](https://github.com/nlohmann/json) | MIT License |
| [cpp-httplib](https://github.com/yhirose/cpp-httplib) | MIT License |

---

**注意**: 本ソフトウェアは数値安定性や極端なエッジケースへの対応において,商用の統計ソフトウェアと同等のレベルではありません. 研究や本番環境で使用する場合は,結果を他のツールで検証することをお勧めします.

# My-templates
AtCoderで使う事前のテンプレート

## ファイル一覧

### template.cpp
C++用の汎用テンプレートコード（コピペ用）

各アルゴリズムやデータ構造が独立しているため、**必要な部分だけコピーして使用できます**。

#### 収録内容

**数学系**
- 繰り返し二乗法（modpow）
- モジュラ逆元（modinv）
- GCD（最大公約数）
- LCM（最小公倍数）
- 組み合わせ計算（nCr, nPr）前計算版
- 素数判定（is_prime）
- 素因数分解（prime_factorize）
- 約数列挙（divisors）
- エラトステネスの篩（sieve）

**データ構造**
- Union-Find（素集合データ構造）
- セグメント木（SegmentTree）
- Fenwick Tree / BIT（Binary Indexed Tree）
- 累積和（2次元）
- ローリングハッシュ（RollingHash）

**グラフアルゴリズム**
- ダイクストラ法（dijkstra）
- 幅優先探索（BFS）
- トポロジカルソート（topological_sort）

### モジュラ逆元まわり
モジュラ演算に特化したコード
- 繰り返し二乗法
- モジュラ逆元計算
- 階乗の前計算
- 組み合わせ（nCr）と順列（nPr）の高速計算

## 使い方

1. `template.cpp` から必要な関数やクラスをコピー
2. 自分のコードにペースト
3. そのまま使用

各関数・クラスの上にコメントで使用例が記載されています。

### コンパイル
```bash
g++ -std=c++17 -O2 -o solution solution.cpp
```

## 注意事項
- `template.cpp` の `MAXN` や `MOD` は必要に応じて変更してください
- グローバル変数の `fact`, `inv_fact` は組み合わせ計算で使用します
- 各アルゴリズムは独立しているため、依存関係に注意してコピーしてください
  - 例: `modinv` は `modpow` に依存
  - 例: `nCr`, `nPr` は `init_fact`, `modinv`, `modpow` に依存

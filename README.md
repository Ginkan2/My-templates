# My-templates
AtCoderで使う事前のテンプレート

## ファイル一覧

### template.cpp
C++用の汎用テンプレートコード
- **マクロ定義**: rep, all, pb など頻出マクロ
- **型定義**: ll, vi, vll など短縮型定義
- **定数**: MOD, INF, 方向ベクトルなど
- **入出力高速化**: cin/coutの高速化設定
- **デバッグ**: debug()マクロ（LOCAL定義時のみ有効）
- **ユーティリティ**: chmax, chmin, gcd, lcm
- **数学関数**: modpow, modinv
- **データ構造**: UnionFind, SegmentTree
- **グラフ**: Edge構造体、Graph型定義

### template.py
Python用の汎用テンプレートコード
- **入力関数**: INT(), LIST(), GRID()など簡潔な入力
- **定数**: MOD, INF
- **ユーティリティ**: 約数列挙, 素因数分解, 素数判定
- **数学関数**: modpow, modinv
- **組み合わせ**: Combinationクラス（前計算でnCr高速化）
- **データ構造**: UnionFind, SegmentTree
- **グラフアルゴリズム**: ダイクストラ法, BFS
- **グリッド探索**: grid_bfs

### モジュラ逆元まわり
モジュラ演算に特化したコード
- 繰り返し二乗法
- モジュラ逆元計算
- 階乗の前計算
- 組み合わせ（nCr）と順列（nPr）の高速計算

## 使い方

### C++
```bash
# コンパイル
g++ -std=c++17 -O2 -o solution template.cpp

# デバッグビルド（debug()が有効になる）
g++ -std=c++17 -O2 -DLOCAL -o solution template.cpp
```

### Python
```bash
# 実行
python3 template.py
```

## Tips
- AtCoderではC++17が使用可能
- Pythonは3.8系が使用可能（PyPy3も利用可）
- 必要な部分だけコピーして使用することを推奨
- ローカルテスト時は`-DLOCAL`フラグでデバッグ出力を有効化

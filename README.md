# My-templates

AtCoder（C++23 (GCC 15.2.0)）で使うテンプレートとライブラリ集です。

## 使い方

1. 毎回 `template/main.cpp`（ACL を使うなら `template/main_acl.cpp`）をコピーして書き始める
2. 必要なライブラリのファイルを開き、**中身を丸ごと `int main()` の上に貼る**
3. 使い方は各ファイルの先頭のコメントに書いてある

- どのファイルも `#include <bits/stdc++.h>` と `using namespace std;` の下に貼れば単体で動く（`math/combination_acl.cpp` だけは `main_acl.cpp` が前提）
- 整数はすべて `long long`、添字は 0 始まり、区間は半開区間 `[l, r)`
- マクロは使っていない
- ACL にある機能も自作版を用意している（下の表の「ACL」の列）。名前が ACL とぶつからないようにしてあるので、`main_acl.cpp` に貼っても使える（`math/modint.cpp` だけは `mint` の名前がぶつかるので、ACL と一緒には使わない）

## 一覧

### template（書き始めのひな形）

| ファイル | 内容 |
|---|---|
| [main.cpp](template/main.cpp) | 基本のひな形（入出力の高速化つき） |
| [main_acl.cpp](template/main_acl.cpp) | ACL を使うときのひな形（`using mint = modint998244353;` つき） |
| [utility.cpp](template/utility.cpp) | `INF`・`chmin` / `chmax`・グリッドの 4 方向 / 8 方向・`in_grid`・`print_yes_no` |

### math（数学）

| ファイル | 内容 | 計算量 | ACL |
|---|---|---|---|
| [combination.cpp](math/combination.cpp) | `nCr`・`nPr`・`nHr`・`fact`（mod 付き。表は自動で伸びる）、パスカルの三角形 | O(1)（表の作成は合計 O(N)） | — |
| [combination_acl.cpp](math/combination_acl.cpp) | 上と同じものを ACL の `mint` で返す版 | 同上 | — |
| [modint.cpp](math/modint.cpp) | 自動で mod を取る整数 `mint` | O(1)（割り算は O(log)） | `modint998244353` |
| [mod_pow.cpp](math/mod_pow.cpp) | `mod_pow`（繰り返し二乗法）・`mod_inv`（逆元） | O(log) | `pow_mod`, `inv_mod` |
| [prime.cpp](math/prime.cpp) | 素数判定（普通 / 高速）・エラトステネスの篩・素因数分解・約数列挙・最小素因数の篩 | O(√N) など | — |
| [integer.cpp](math/integer.cpp) | 切り捨て / 切り上げの割り算・`isqrt`・`ipow`・拡張ユークリッド・中国剰余定理 | O(log) | `crt` |
| [matrix_pow.cpp](math/matrix_pow.cpp) | 行列の積・累乗（フィボナッチ数など） | O(K³ log N) | — |

### data_structure（データ構造）

| ファイル | 内容 | 計算量 | ACL |
|---|---|---|---|
| [union_find.cpp](data_structure/union_find.cpp) | Union-Find（グループ分け） | ほぼ O(1) | `dsu` |
| [weighted_union_find.cpp](data_structure/weighted_union_find.cpp) | 重み付き Union-Find（頂点どうしの差を管理） | ほぼ O(1) | — |
| [fenwick_tree.cpp](data_structure/fenwick_tree.cpp) | BIT（1 点に足す・区間の和）、転倒数の例つき | O(log N) | `fenwick_tree` |
| [segment_tree.cpp](data_structure/segment_tree.cpp) | セグメント木（1 点変更・区間の最小 / 最大 / 和など、二分探索つき） | O(log N) | `segtree` |
| [lazy_segment_tree.cpp](data_structure/lazy_segment_tree.cpp) | 遅延セグメント木（区間に足す / 変更する・区間の最小 / 和など） | O(log N) | `lazy_segtree` |
| [sparse_table.cpp](data_structure/sparse_table.cpp) | Sparse Table（値が変わらない配列の区間最小 / 最大） | O(1) | — |
| [ordered_set.cpp](data_structure/ordered_set.cpp) | k 番目の要素・x 未満の個数が分かる set | O(log N) | — |

### graph（グラフ）

| ファイル | 内容 | 計算量 | ACL |
|---|---|---|---|
| [bfs.cpp](graph/bfs.cpp) | 幅優先探索（グラフ / グリッド） | O(N + M) | — |
| [zero_one_bfs.cpp](graph/zero_one_bfs.cpp) | 0-1 BFS（辺の長さが 0 か 1） | O(N + M) | — |
| [dijkstra.cpp](graph/dijkstra.cpp) | ダイクストラ法（経路復元つき） | O((N + M) log N) | — |
| [bellman_ford.cpp](graph/bellman_ford.cpp) | ベルマン・フォード法（負の辺・負の閉路の判定） | O(NM) | — |
| [warshall_floyd.cpp](graph/warshall_floyd.cpp) | ワーシャル・フロイド法（全点対の最短距離） | O(N³) | — |
| [topological_sort.cpp](graph/topological_sort.cpp) | トポロジカルソート（辞書順最小・閉路の判定） | O((N + M) log N) | — |
| [kruskal.cpp](graph/kruskal.cpp) | クラスカル法（最小全域木） | O(M log M) | — |
| [lca.cpp](graph/lca.cpp) | 最小共通祖先・木の 2 頂点の距離 | O(log N) | — |
| [tree_diameter.cpp](graph/tree_diameter.cpp) | 木の直径 | O(N) | — |
| [scc.cpp](graph/scc.cpp) | 強連結成分分解（トポロジカル順） | O(N + M) | `scc_graph` |
| [max_flow.cpp](graph/max_flow.cpp) | 最大流（Dinic 法）・最小カット | O(N²M) | `mf_graph` |
| [min_cost_flow.cpp](graph/min_cost_flow.cpp) | 最小費用流 | O(F (N + M) log N) | `mcf_graph` |

### string（文字列）

| ファイル | 内容 | 計算量 | ACL |
|---|---|---|---|
| [rolling_hash.cpp](string/rolling_hash.cpp) | ローリングハッシュ（部分文字列の一致判定） | O(1) | — |
| [z_function.cpp](string/z_function.cpp) | Z アルゴリズム（パターン検索の例つき） | O(N) | `z_algorithm` |
| [run_length.cpp](string/run_length.cpp) | ランレングス圧縮 | O(N) | — |

### algorithm（その他の定番）

| ファイル | 内容 | 計算量 |
|---|---|---|
| [prefix_sum.cpp](algorithm/prefix_sum.cpp) | 累積和（1 次元 / 2 次元）・いもす法（1 次元 / 2 次元） | O(1) |
| [coordinate_compression.cpp](algorithm/coordinate_compression.cpp) | 座標圧縮 | O(N log N) |
| [binary_search.cpp](algorithm/binary_search.cpp) | 答えで二分探索（整数 / 実数）、`lower_bound` のメモ | O(log) |
| [lis.cpp](algorithm/lis.cpp) | 最長増加部分列（長さ・復元） | O(N log N) |
| [enumeration.cpp](algorithm/enumeration.cpp) | 組合せ・直積の列挙、bit 全探索 / 順列全探索のメモ | — |

## 動作確認

すべてのファイルを g++ 13（`-std=gnu++23` と `-std=c++20`）と clang++（`-std=c++20`）でコンパイルし、愚直解や ACL とランダムな入力で突き合わせて確認済み。

// ============================================================
// Sparse Table: 配列が変わらないときの区間最小・最大を O(1) で求める
// ------------------------------------------------------------
// 使い方:
//   auto op = [](long long a, long long b) { return min(a, b); };
//   SparseTable st(a, op);     // a は vector<long long>
//   st.prod(l, r);             // op(a[l], ..., a[r-1])（半開区間 [l, r)、l < r であること）
// 使える op: min, max, gcd など「同じ要素を 2 回使っても結果が変わらない」演算
// 計算量: 前計算 O(N log N)、prod は O(1)
// 注意: 値を変更したいときはセグメント木を使う
// ============================================================
template <class T, class Op> struct SparseTable {
  Op op;
  vector<vector<T>> table;
  vector<long long> lg;

  SparseTable(const vector<T>& v, Op op_) : op(op_) {
    long long n = v.size();
    lg.assign(n + 1, 0);
    for(long long i = 2; i <= n; i++){
      lg[i] = lg[i / 2] + 1;
    }
    table.assign(lg[n] + 1, v);
    for(long long k = 1; (1LL << k) <= n; k++){
      for(long long i = 0; i + (1LL << k) <= n; i++){
        table[k][i] = op(table[k-1][i], table[k-1][i + (1LL << (k - 1))]);
      }
    }
  }

  T prod(long long l, long long r) {
    long long k = lg[r - l];
    return op(table[k][l], table[k][r - (1LL << k)]);
  }
};

// ============================================================
// 座標圧縮: 値を「小さい順に 0, 1, 2, ...」に置き換える
// ------------------------------------------------------------
// 使い方:
//   auto [b, vals] = compress(a);
//   // a = {100, 5, 100, 30} → b = {2, 0, 2, 1}、vals = {5, 30, 100}
//   b[i]       : a[i] が小さい方から何番目の値か（0 始まり。同じ値は同じ番号）
//   vals[k]    : 番号 k の元の値
//   lower_bound(vals.begin(), vals.end(), x) - vals.begin()   // 値 x の番号
// 計算量: O(N log N)
// ============================================================
pair<vector<long long>, vector<long long>> compress(const vector<long long>& a) {
  vector<long long> vals = a;
  sort(vals.begin(), vals.end());
  vals.erase(unique(vals.begin(), vals.end()), vals.end());
  long long n = a.size();
  vector<long long> b(n);
  for(long long i = 0; i < n; i++){
    b[i] = lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin();
  }
  return {b, vals};
}

// ============================================================
// クラスカル法: 最小全域木の重みの合計
// ------------------------------------------------------------
// 使い方:
//   vector<tuple<long long, long long, long long>> edges;   // {u, v, 重み}（無向）
//   edges.push_back({u, v, c});
//   long long total = kruskal(N, edges);   // 全体がつながらないときは -1
// 計算量: O(M log M)
// ============================================================
long long kruskal(long long n, vector<tuple<long long, long long, long long>> edges) {
  sort(edges.begin(), edges.end(), [](const auto& a, const auto& b) {
    return get<2>(a) < get<2>(b);
  });
  vector<long long> par(n), sz(n, 1);
  for(long long i = 0; i < n; i++){
    par[i] = i;
  }
  auto find = [&](long long x) {
    while(par[x] != x){
      par[x] = par[par[x]];
      x = par[x];
    }
    return x;
  };
  long long total = 0, used = 0;
  for(auto [u, v, c] : edges){
    u = find(u);
    v = find(v);
    if(u == v){
      continue;
    }
    if(sz[u] < sz[v]){
      swap(u, v);
    }
    par[v] = u;
    sz[u] += sz[v];
    total += c;
    used++;
  }
  if(used != n - 1){
    return -1;
  }
  return total;
}

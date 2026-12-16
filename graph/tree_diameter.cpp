// ============================================================
// 木の直径: 木の中で一番遠い 2 頂点とその距離
// ------------------------------------------------------------
// 使い方:
//   vector<vector<long long>> G(N);   // 木（無向。G[a].push_back(b); G[b].push_back(a);）
//   auto [d, a, b] = tree_diameter(G);   // 直径 d（辺の本数）、両端の頂点 a, b
// 計算量: O(N)
// ============================================================
tuple<long long, long long, long long> tree_diameter(const vector<vector<long long>>& G) {
  long long n = G.size();
  auto farthest = [&](long long s) {
    vector<long long> dist(n, -1);
    queue<long long> q;
    dist[s] = 0;
    q.push(s);
    long long last = s;
    while(!q.empty()){
      long long v = q.front();
      q.pop();
      last = v;
      for(long long nv : G[v]){
        if(dist[nv] != -1){
          continue;
        }
        dist[nv] = dist[v] + 1;
        q.push(nv);
      }
    }
    return make_pair(last, dist[last]);
  };
  long long a = farthest(0).first;
  auto [b, d] = farthest(a);
  return {d, a, b};
}

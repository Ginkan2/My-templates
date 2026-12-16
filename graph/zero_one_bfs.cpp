// ============================================================
// 0-1 BFS: 辺の長さが 0 か 1 だけのときの最短距離
// ------------------------------------------------------------
// 使い方:
//   vector<vector<pair<long long, long long>>> G(N);   // G[v] = {行き先, 長さ(0 か 1)} の一覧
//   G[a].push_back({b, c});
//   vector<long long> dist = zero_one_bfs(G, s);       // 行けない頂点は -1
// 例: グリッドで「壁を壊すとコスト 1」のような問題
// 計算量: O(N + M)
// ============================================================
vector<long long> zero_one_bfs(const vector<vector<pair<long long, long long>>>& G, long long s) {
  long long n = G.size();
  vector<long long> dist(n, -1);
  deque<pair<long long, long long>> dq;  // {距離, 頂点}
  dq.push_back({0, s});
  while(!dq.empty()){
    auto [d, v] = dq.front();
    dq.pop_front();
    if(dist[v] != -1){
      continue;
    }
    dist[v] = d;
    for(auto [nv, c] : G[v]){
      if(dist[nv] != -1){
        continue;
      }
      if(c == 0){
        dq.push_front({d, nv});
      }
      else{
        dq.push_back({d + 1, nv});
      }
    }
  }
  return dist;
}

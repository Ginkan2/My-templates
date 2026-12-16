// ============================================================
// ダイクストラ法: 辺の長さが 0 以上のときの最短距離
// ------------------------------------------------------------
// 使い方:
//   vector<vector<pair<long long, long long>>> G(N);   // G[v] = {行き先, 長さ} の一覧
//   G[a].push_back({b, c});                            // 辺 a → b（長さ c）
//   vector<long long> dist = dijkstra(G, s);           // 行けない頂点は -1
//   vector<long long> path = dijkstra_path(G, s, t);   // s から t への最短経路の頂点の列
//                                                      // （s と t を含む。行けなければ空）
// 計算量: O((N + M) log N)
// 注意: 長さが負の辺があるときは bellman_ford.cpp を使う
// ============================================================
vector<long long> dijkstra(const vector<vector<pair<long long, long long>>>& G, long long s) {
  long long n = G.size();
  vector<long long> dist(n, -1);
  priority_queue<pair<long long, long long>, vector<pair<long long, long long>>, greater<pair<long long, long long>>> pq;
  dist[s] = 0;
  pq.push({0, s});
  while(!pq.empty()){
    auto [d, v] = pq.top();
    pq.pop();
    if(d != dist[v]){
      continue;
    }
    for(auto [nv, c] : G[v]){
      long long nd = d + c;
      if(dist[nv] == -1 || nd < dist[nv]){
        dist[nv] = nd;
        pq.push({nd, nv});
      }
    }
  }
  return dist;
}

vector<long long> dijkstra_path(const vector<vector<pair<long long, long long>>>& G, long long s, long long t) {
  long long n = G.size();
  vector<long long> dist(n, -1), prev(n, -1);
  priority_queue<pair<long long, long long>, vector<pair<long long, long long>>, greater<pair<long long, long long>>> pq;
  dist[s] = 0;
  pq.push({0, s});
  while(!pq.empty()){
    auto [d, v] = pq.top();
    pq.pop();
    if(d != dist[v]){
      continue;
    }
    for(auto [nv, c] : G[v]){
      long long nd = d + c;
      if(dist[nv] == -1 || nd < dist[nv]){
        dist[nv] = nd;
        prev[nv] = v;
        pq.push({nd, nv});
      }
    }
  }
  vector<long long> path;
  if(dist[t] == -1){
    return path;
  }
  for(long long v = t; v != -1; v = prev[v]){
    path.push_back(v);
  }
  reverse(path.begin(), path.end());
  return path;
}

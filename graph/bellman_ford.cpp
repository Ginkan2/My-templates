// ============================================================
// ベルマン・フォード法: 負の長さの辺があってもよい最短距離
// ------------------------------------------------------------
// 使い方:
//   vector<tuple<long long, long long, long long>> edges;   // {from, to, 長さ}
//   edges.push_back({a, b, c});                             // 辺 a → b（長さ c、負でもよい）
//   vector<long long> dist = bellman_ford(N, edges, s);
//   dist[v] == LLONG_MAX : s から v へ行けない
//   dist[v] == LLONG_MIN : 負の閉路を通って、いくらでも短くできる
//   それ以外             : 最短距離
// 計算量: O(NM)
// ============================================================
vector<long long> bellman_ford(long long n, const vector<tuple<long long, long long, long long>>& edges, long long s) {
  vector<long long> dist(n, LLONG_MAX);
  dist[s] = 0;
  for(long long i = 0; i < n - 1; i++){
    bool updated = false;
    for(auto [a, b, c] : edges){
      if(dist[a] == LLONG_MAX){
        continue;
      }
      if(dist[a] + c < dist[b]){
        dist[b] = dist[a] + c;
        updated = true;
      }
    }
    if(!updated){
      break;
    }
  }
  // まだ短くできる頂点と、そこから行ける頂点を LLONG_MIN にする
  for(long long i = 0; i < n; i++){
    for(auto [a, b, c] : edges){
      if(dist[a] == LLONG_MAX){
        continue;
      }
      if(dist[a] == LLONG_MIN || dist[a] + c < dist[b]){
        dist[b] = LLONG_MIN;
      }
    }
  }
  return dist;
}

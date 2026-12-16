// ============================================================
// ワーシャル・フロイド法: すべての 2 頂点間の最短距離
// ------------------------------------------------------------
// 使い方:
//   vector<vector<long long>> dist(N, vector<long long>(N, LLONG_MAX));
//   for(long long i = 0; i < N; i++){ dist[i][i] = 0; }
//   dist[a][b] = min(dist[a][b], c);   // 辺 a → b（長さ c）。無向なら dist[b][a] も
//   warshall_floyd(dist);              // dist[i][j] が i から j への最短距離になる
//   dist[i][j] == LLONG_MAX : i から j へ行けない
//   dist[i][i] < 0          : 負の閉路がある
// 計算量: O(N^3)（N は 400 程度まで）
// ============================================================
void warshall_floyd(vector<vector<long long>>& dist) {
  long long n = dist.size();
  for(long long k = 0; k < n; k++){
    for(long long i = 0; i < n; i++){
      if(dist[i][k] == LLONG_MAX){
        continue;
      }
      for(long long j = 0; j < n; j++){
        if(dist[k][j] == LLONG_MAX){
          continue;
        }
        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
      }
    }
  }
}

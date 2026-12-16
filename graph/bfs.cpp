// ============================================================
// 幅優先探索（BFS）: 辺の長さがすべて 1 のときの最短距離
// ------------------------------------------------------------
// 使い方（グラフ）:
//   vector<vector<long long>> G(N);   // G[v] = v から直接行ける頂点の一覧
//   G[a].push_back(b);                // 辺 a → b（無向なら G[b].push_back(a) も）
//   vector<long long> dist = bfs(G, s);   // dist[v] = s から v への最短距離（行けなければ -1）
// 使い方（グリッド）:
//   vector<string> S(H);              // '#' が壁
//   auto dist = grid_bfs(S, sx, sy);  // dist[x][y] = (sx, sy) からの最短手数（行けなければ -1）
// 計算量: グラフは O(N + M)、グリッドは O(HW)
// ============================================================
vector<long long> bfs(const vector<vector<long long>>& G, long long s) {
  long long n = G.size();
  vector<long long> dist(n, -1);
  queue<long long> q;
  dist[s] = 0;
  q.push(s);
  while(!q.empty()){
    long long v = q.front();
    q.pop();
    for(long long nv : G[v]){
      if(dist[nv] != -1){
        continue;
      }
      dist[nv] = dist[v] + 1;
      q.push(nv);
    }
  }
  return dist;
}

vector<vector<long long>> grid_bfs(const vector<string>& S, long long sx, long long sy) {
  long long H = S.size(), W = S[0].size();
  const long long dx[4] = {1, 0, -1, 0};
  const long long dy[4] = {0, 1, 0, -1};
  vector<vector<long long>> dist(H, vector<long long>(W, -1));
  queue<pair<long long, long long>> q;
  dist[sx][sy] = 0;
  q.push({sx, sy});
  while(!q.empty()){
    auto [x, y] = q.front();
    q.pop();
    for(long long k = 0; k < 4; k++){
      long long nx = x + dx[k], ny = y + dy[k];
      if(nx < 0 || nx >= H || ny < 0 || ny >= W){
        continue;
      }
      if(S[nx][ny] == '#' || dist[nx][ny] != -1){
        continue;
      }
      dist[nx][ny] = dist[x][y] + 1;
      q.push({nx, ny});
    }
  }
  return dist;
}

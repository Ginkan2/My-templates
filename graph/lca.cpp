// ============================================================
// 最小共通祖先（LCA）: 木の 2 頂点の共通の祖先で一番深いもの
// ------------------------------------------------------------
// 使い方:
//   vector<vector<long long>> G(N);   // 木（無向。G[a].push_back(b); G[b].push_back(a);）
//   LCA lca(G, root);                 // root を根とする（省略すると 0）
//   lca.lca(u, v);                    // u と v の最小共通祖先
//   lca.dist(u, v);                   // u と v の距離（辺の本数）
//   lca.depth[v];                     // 根から v までの距離
// 計算量: 前計算 O(N log N)、1 回 O(log N)
// ============================================================
struct LCA {
  long long n, LOG;
  vector<vector<long long>> up;   // up[k][v] = v から 2^k 回親をたどった頂点
  vector<long long> depth;

  LCA(const vector<vector<long long>>& G, long long root = 0) {
    n = G.size();
    LOG = 1;
    while((1LL << LOG) < n){
      LOG++;
    }
    up.assign(LOG, vector<long long>(n, root));
    depth.assign(n, -1);
    queue<long long> q;
    depth[root] = 0;
    q.push(root);
    while(!q.empty()){
      long long v = q.front();
      q.pop();
      for(long long nv : G[v]){
        if(depth[nv] != -1){
          continue;
        }
        depth[nv] = depth[v] + 1;
        up[0][nv] = v;
        q.push(nv);
      }
    }
    for(long long k = 1; k < LOG; k++){
      for(long long v = 0; v < n; v++){
        up[k][v] = up[k-1][up[k-1][v]];
      }
    }
  }

  long long lca(long long u, long long v) {
    if(depth[u] < depth[v]){
      swap(u, v);
    }
    long long diff = depth[u] - depth[v];
    for(long long k = 0; k < LOG; k++){
      if((diff >> k) & 1){
        u = up[k][u];
      }
    }
    if(u == v){
      return u;
    }
    for(long long k = LOG - 1; k >= 0; k--){
      if(up[k][u] != up[k][v]){
        u = up[k][u];
        v = up[k][v];
      }
    }
    return up[0][u];
  }

  long long dist(long long u, long long v) {
    return depth[u] + depth[v] - 2 * depth[lca(u, v)];
  }
};

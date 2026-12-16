// ============================================================
// トポロジカルソート: 辺 a → b なら a が b より前に来る並べ方
// ------------------------------------------------------------
// 使い方:
//   vector<vector<long long>> G(N);    // G[a].push_back(b) で辺 a → b
//   vector<long long> order = topological_sort(G);
//   order.size() < N なら閉路がある（並べられない）
// 並べ方が何通りもあるときは、辞書順で最小のものを返す
// 計算量: O((N + M) log N)
// ============================================================
vector<long long> topological_sort(const vector<vector<long long>>& G) {
  long long n = G.size();
  vector<long long> indeg(n, 0);
  for(long long v = 0; v < n; v++){
    for(long long nv : G[v]){
      indeg[nv]++;
    }
  }
  priority_queue<long long, vector<long long>, greater<long long>> pq;
  for(long long v = 0; v < n; v++){
    if(indeg[v] == 0){
      pq.push(v);
    }
  }
  vector<long long> order;
  while(!pq.empty()){
    long long v = pq.top();
    pq.pop();
    order.push_back(v);
    for(long long nv : G[v]){
      indeg[nv]--;
      if(indeg[nv] == 0){
        pq.push(nv);
      }
    }
  }
  return order;
}

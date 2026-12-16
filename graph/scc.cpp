// ============================================================
// 強連結成分分解（SCC）: 互いに行き来できる頂点のグループに分ける  （ACL: atcoder::scc_graph）
// ------------------------------------------------------------
// 使い方:
//   vector<vector<long long>> G(N);   // 有向グラフ（G[a].push_back(b) で辺 a → b）
//   vector<vector<long long>> groups = scc_decomposition(G);
//   groups[i] = i 番目の強連結成分に含まれる頂点の一覧
//   グループはトポロジカル順（前のグループから後ろのグループへの辺しかない）
// 計算量: O(N + M)
// ============================================================
vector<vector<long long>> scc_decomposition(const vector<vector<long long>>& G) {
  long long n = G.size();
  vector<vector<long long>> rG(n);   // 辺を逆向きにしたグラフ
  for(long long v = 0; v < n; v++){
    for(long long nv : G[v]){
      rG[nv].push_back(v);
    }
  }
  // 1 回目: 帰りがけ順を記録する（再帰を使わない DFS）
  vector<long long> order;
  vector<bool> used(n, false);
  for(long long s = 0; s < n; s++){
    if(used[s]){
      continue;
    }
    vector<pair<long long, long long>> st;   // {頂点, 次に見る辺の番号}
    st.push_back({s, 0});
    used[s] = true;
    while(!st.empty()){
      long long v = st.back().first;
      long long i = st.back().second;
      if(i < (long long)G[v].size()){
        st.back().second++;
        long long nv = G[v][i];
        if(!used[nv]){
          used[nv] = true;
          st.push_back({nv, 0});
        }
      }
      else{
        order.push_back(v);
        st.pop_back();
      }
    }
  }
  // 2 回目: 帰りがけ順の遅い方から、逆向きのグラフでたどる
  vector<long long> comp(n, -1);
  vector<vector<long long>> groups;
  for(long long idx = n - 1; idx >= 0; idx--){
    long long s = order[idx];
    if(comp[s] != -1){
      continue;
    }
    long long c = groups.size();
    groups.push_back({});
    vector<long long> st = {s};
    comp[s] = c;
    while(!st.empty()){
      long long v = st.back();
      st.pop_back();
      groups[c].push_back(v);
      for(long long nv : rG[v]){
        if(comp[nv] == -1){
          comp[nv] = c;
          st.push_back(nv);
        }
      }
    }
  }
  return groups;
}

// ============================================================
// 最大流（Dinic 法）                     （ACL: atcoder::mf_graph）
// ------------------------------------------------------------
// 使い方:
//   MaxFlow mf(N);                     // 頂点 0 〜 N-1、辺なし
//   long long id = mf.add_edge(a, b, cap);   // 辺 a → b（容量 cap）。辺の番号を返す
//   long long f = mf.flow(s, t);       // s から t へ流せるだけ流し、流した量を返す
//   mf.edge_flow(id);                  // その辺に流れている量（flow のあとで使う）
//   vector<bool> cut = mf.min_cut(s);  // flow のあとで、最小カットの s 側の頂点が true
// 例: 二部マッチング → 超頂点 s から左側へ容量 1、左→右に容量 1、右側から超頂点 t へ容量 1
// 計算量: O(N^2 M)（実際はかなり速い）
// ============================================================
struct MaxFlow {
  struct Edge {
    long long to, cap, rev;
  };
  vector<vector<Edge>> G;
  vector<pair<long long, long long>> pos;   // 追加した辺が G のどこにあるか
  vector<long long> level, iter;

  MaxFlow(long long n) : G(n) {}

  long long add_edge(long long from, long long to, long long cap) {
    pos.push_back({from, (long long)G[from].size()});
    long long from_id = G[from].size(), to_id = G[to].size();
    if(from == to){
      to_id++;
    }
    G[from].push_back({to, cap, to_id});
    G[to].push_back({from, 0, from_id});
    return pos.size() - 1;
  }

  bool build_level(long long s, long long t) {
    level.assign(G.size(), -1);
    queue<long long> q;
    level[s] = 0;
    q.push(s);
    while(!q.empty()){
      long long v = q.front();
      q.pop();
      for(auto& e : G[v]){
        if(e.cap > 0 && level[e.to] == -1){
          level[e.to] = level[v] + 1;
          q.push(e.to);
        }
      }
    }
    return level[t] != -1;
  }

  long long dfs(long long v, long long t, long long f) {
    if(v == t){
      return f;
    }
    for(long long& i = iter[v]; i < (long long)G[v].size(); i++){
      Edge& e = G[v][i];
      if(e.cap > 0 && level[v] < level[e.to]){
        long long d = dfs(e.to, t, min(f, e.cap));
        if(d > 0){
          e.cap -= d;
          G[e.to][e.rev].cap += d;
          return d;
        }
      }
    }
    return 0;
  }

  long long flow(long long s, long long t) {
    long long total = 0;
    while(build_level(s, t)){
      iter.assign(G.size(), 0);
      while(true){
        long long f = dfs(s, t, LLONG_MAX);
        if(f == 0){
          break;
        }
        total += f;
      }
    }
    return total;
  }

  long long edge_flow(long long id) {
    auto [v, i] = pos[id];
    Edge& e = G[v][i];
    return G[e.to][e.rev].cap;
  }

  vector<bool> min_cut(long long s) {
    vector<bool> visited(G.size(), false);
    queue<long long> q;
    visited[s] = true;
    q.push(s);
    while(!q.empty()){
      long long v = q.front();
      q.pop();
      for(auto& e : G[v]){
        if(e.cap > 0 && !visited[e.to]){
          visited[e.to] = true;
          q.push(e.to);
        }
      }
    }
    return visited;
  }
};

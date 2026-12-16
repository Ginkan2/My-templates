// ============================================================
// 最小費用流                              （ACL: atcoder::mcf_graph）
// ------------------------------------------------------------
// 使い方:
//   MinCostFlow mcf(N);
//   mcf.add_edge(a, b, cap, cost);           // 辺 a → b（容量 cap、1 流すごとに cost）
//   auto [f, c] = mcf.flow(s, t, limit);     // s から t へ最大 limit だけ流す
//                                            // {流した量, かかったコストの合計} を返す
//   auto [f, c] = mcf.flow(s, t);            // limit を省略すると流せるだけ流す
// 計算量: O(F (N + M) log N)（F は流す量）
// 注意: cost は 0 以上にすること。flow は 1 つのグラフに 1 回だけ呼ぶ
// ============================================================
struct MinCostFlow {
  struct Edge {
    long long to, cap, cost, rev;
  };
  vector<vector<Edge>> G;

  MinCostFlow(long long n) : G(n) {}

  void add_edge(long long from, long long to, long long cap, long long cost) {
    long long from_id = G[from].size(), to_id = G[to].size();
    if(from == to){
      to_id++;
    }
    G[from].push_back({to, cap, cost, to_id});
    G[to].push_back({from, 0, -cost, from_id});
  }

  pair<long long, long long> flow(long long s, long long t, long long limit = LLONG_MAX) {
    long long n = G.size();
    vector<long long> h(n, 0), dist(n), pv(n), pe(n);   // h はポテンシャル
    long long total_flow = 0, total_cost = 0;
    while(total_flow < limit){
      dist.assign(n, LLONG_MAX);
      priority_queue<pair<long long, long long>, vector<pair<long long, long long>>, greater<pair<long long, long long>>> pq;
      dist[s] = 0;
      pq.push({0, s});
      while(!pq.empty()){
        auto [d, v] = pq.top();
        pq.pop();
        if(dist[v] < d){
          continue;
        }
        for(long long i = 0; i < (long long)G[v].size(); i++){
          Edge& e = G[v][i];
          if(e.cap <= 0){
            continue;
          }
          long long nd = d + e.cost + h[v] - h[e.to];
          if(nd < dist[e.to]){
            dist[e.to] = nd;
            pv[e.to] = v;
            pe[e.to] = i;
            pq.push({nd, e.to});
          }
        }
      }
      if(dist[t] == LLONG_MAX){
        break;
      }
      for(long long v = 0; v < n; v++){
        if(dist[v] != LLONG_MAX){
          h[v] += dist[v];
        }
      }
      long long d = limit - total_flow;
      for(long long v = t; v != s; v = pv[v]){
        d = min(d, G[pv[v]][pe[v]].cap);
      }
      for(long long v = t; v != s; v = pv[v]){
        Edge& e = G[pv[v]][pe[v]];
        e.cap -= d;
        G[v][e.rev].cap += d;
      }
      total_flow += d;
      total_cost += d * h[t];
    }
    return {total_flow, total_cost};
  }
};

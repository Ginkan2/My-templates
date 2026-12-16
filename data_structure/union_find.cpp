// ============================================================
// Union-Find（グループ分け）              （ACL: atcoder::dsu）
// ------------------------------------------------------------
// 使い方:
//   UnionFind uf(N);       // 頂点 0 〜 N-1 をそれぞれ別のグループにする
//   uf.unite(a, b);        // a と b のグループをまとめる（別グループだったら true）
//   uf.same(a, b);         // a と b が同じグループなら true
//   uf.size(a);            // a が属するグループの頂点数
//   uf.leader(a);          // a が属するグループの代表の頂点
//   uf.groups();           // グループごとの頂点の一覧
// 計算量: unite, same, size, leader はほぼ O(1)、groups は O(N)
// ============================================================
struct UnionFind {
  vector<long long> parent;  // 代表なら -(グループの大きさ)、それ以外は親の頂点

  UnionFind(long long n) : parent(n, -1) {}

  long long leader(long long x) {
    if(parent[x] < 0){
      return x;
    }
    return parent[x] = leader(parent[x]);
  }

  bool unite(long long a, long long b) {
    a = leader(a);
    b = leader(b);
    if(a == b){
      return false;
    }
    if(-parent[a] < -parent[b]){
      swap(a, b);
    }
    parent[a] += parent[b];
    parent[b] = a;
    return true;
  }

  bool same(long long a, long long b) {
    return leader(a) == leader(b);
  }

  long long size(long long x) {
    return -parent[leader(x)];
  }

  vector<vector<long long>> groups() {
    long long n = parent.size();
    vector<vector<long long>> member(n);
    for(long long i = 0; i < n; i++){
      member[leader(i)].push_back(i);
    }
    vector<vector<long long>> res;
    for(long long i = 0; i < n; i++){
      if(!member[i].empty()){
        res.push_back(member[i]);
      }
    }
    return res;
  }
};

// ============================================================
// 重み付き Union-Find（頂点どうしの「差」を管理する）
// ------------------------------------------------------------
// 使い方:
//   WeightedUnionFind uf(N);
//   uf.unite(a, b, w);     // 「b の値 - a の値 = w」という情報を追加
//                          // それまでの情報と矛盾したら false を返す
//   uf.same(a, b);         // a と b の差が分かっているなら true
//   uf.diff(a, b);         // b の値 - a の値（same(a, b) のときだけ使う）
//   uf.size(a);            // a が属するグループの頂点数
// 計算量: ほぼ O(1)
// ============================================================
struct WeightedUnionFind {
  vector<long long> parent;       // 代表なら -(グループの大きさ)、それ以外は親の頂点
  vector<long long> diff_weight;  // (自分の値) - (親の値)

  WeightedUnionFind(long long n) : parent(n, -1), diff_weight(n, 0) {}

  long long leader(long long x) {
    if(parent[x] < 0){
      return x;
    }
    long long r = leader(parent[x]);
    diff_weight[x] += diff_weight[parent[x]];
    return parent[x] = r;
  }

  // 代表から見た x の値
  long long weight(long long x) {
    leader(x);
    return diff_weight[x];
  }

  bool unite(long long a, long long b, long long w) {
    w += weight(a);
    w -= weight(b);
    a = leader(a);
    b = leader(b);
    if(a == b){
      return w == 0;
    }
    if(-parent[a] < -parent[b]){
      swap(a, b);
      w = -w;
    }
    parent[a] += parent[b];
    parent[b] = a;
    diff_weight[b] = w;
    return true;
  }

  bool same(long long a, long long b) {
    return leader(a) == leader(b);
  }

  long long diff(long long a, long long b) {
    return weight(b) - weight(a);
  }

  long long size(long long x) {
    return -parent[leader(x)];
  }
};

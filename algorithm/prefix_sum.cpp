// ============================================================
// 累積和・いもす法（1 次元・2 次元）
// ------------------------------------------------------------
// 使い方（1 次元の累積和）:
//   vector<long long> s = prefix_sum(a);   // s[i] = a[0] + ... + a[i-1]（長さ N+1）
//   s[r] - s[l];                           // a[l] + ... + a[r-1]（半開区間 [l, r)）
// 使い方（2 次元の累積和）:
//   PrefixSum2D ps(a);                     // a は vector<vector<long long>>（H 行 W 列）
//   ps.sum(x1, y1, x2, y2);                // 行 [x1, x2)、列 [y1, y2) の長方形の和
// 使い方（1 次元のいもす法: 区間にまとめて足してから、最後に確定）:
//   Imos1D im(N);
//   im.add(l, r, v);                       // a[l] 〜 a[r-1] に v を足す
//   vector<long long> a = im.build();      // 長さ N の結果
// 使い方（2 次元のいもす法）:
//   Imos2D im(H, W);
//   im.add(x1, y1, x2, y2, v);             // 行 [x1, x2)、列 [y1, y2) の長方形に v を足す
//   vector<vector<long long>> a = im.build();
// 計算量: 前計算・build は O(N) または O(HW)、1 回の和・add は O(1)
// ============================================================
vector<long long> prefix_sum(const vector<long long>& a) {
  long long n = a.size();
  vector<long long> s(n + 1, 0);
  for(long long i = 0; i < n; i++){
    s[i+1] = s[i] + a[i];
  }
  return s;
}

struct PrefixSum2D {
  vector<vector<long long>> s;

  PrefixSum2D(const vector<vector<long long>>& a) {
    long long H = a.size(), W = (H == 0 ? 0 : a[0].size());
    s.assign(H + 1, vector<long long>(W + 1, 0));
    for(long long i = 0; i < H; i++){
      for(long long j = 0; j < W; j++){
        s[i+1][j+1] = s[i][j+1] + s[i+1][j] - s[i][j] + a[i][j];
      }
    }
  }

  long long sum(long long x1, long long y1, long long x2, long long y2) {
    return s[x2][y2] - s[x1][y2] - s[x2][y1] + s[x1][y1];
  }
};

struct Imos1D {
  long long n;
  vector<long long> d;

  Imos1D(long long n_) : n(n_), d(n_ + 1, 0) {}

  void add(long long l, long long r, long long v) {
    d[l] += v;
    d[r] -= v;
  }

  vector<long long> build() {
    vector<long long> a(n);
    long long cur = 0;
    for(long long i = 0; i < n; i++){
      cur += d[i];
      a[i] = cur;
    }
    return a;
  }
};

struct Imos2D {
  long long H, W;
  vector<vector<long long>> d;

  Imos2D(long long H_, long long W_) : H(H_), W(W_), d(H_ + 1, vector<long long>(W_ + 1, 0)) {}

  void add(long long x1, long long y1, long long x2, long long y2, long long v) {
    d[x1][y1] += v;
    d[x1][y2] -= v;
    d[x2][y1] -= v;
    d[x2][y2] += v;
  }

  vector<vector<long long>> build() {
    vector<vector<long long>> a = d;
    for(long long i = 0; i <= H; i++){
      for(long long j = 1; j <= W; j++){
        a[i][j] += a[i][j-1];
      }
    }
    for(long long i = 1; i <= H; i++){
      for(long long j = 0; j <= W; j++){
        a[i][j] += a[i-1][j];
      }
    }
    a.resize(H);
    for(long long i = 0; i < H; i++){
      a[i].resize(W);
    }
    return a;
  }
};

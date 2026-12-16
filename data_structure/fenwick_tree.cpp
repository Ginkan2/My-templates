// ============================================================
// Fenwick Tree（BIT）: 1 点に足す・区間の和    （ACL: atcoder::fenwick_tree）
// ------------------------------------------------------------
// 使い方:
//   FenwickTree bit(N);    // 長さ N、すべて 0（添字は 0 〜 N-1）
//   bit.add(p, x);         // a[p] += x
//   bit.sum(r);            // a[0] + ... + a[r-1]
//   bit.sum(l, r);         // a[l] + ... + a[r-1]（半開区間 [l, r)）
// 計算量: O(log N)
// 例: 転倒数（i < j かつ a[i] > a[j] の組の数）。a の値は 0 〜 M-1 とする
//   FenwickTree bit(M);
//   long long inv = 0;
//   for(long long j = 0; j < N; j++){
//     inv += j - bit.sum(a[j] + 1);   // それまでに出た a[j] より大きい値の数
//     bit.add(a[j], 1);
//   }
// ============================================================
struct FenwickTree {
  long long n;
  vector<long long> data;

  FenwickTree(long long n_) : n(n_), data(n_ + 1, 0) {}

  void add(long long p, long long x) {
    for(p++; p <= n; p += p & -p){
      data[p] += x;
    }
  }

  long long sum(long long r) {
    long long s = 0;
    for(; r > 0; r -= r & -r){
      s += data[r];
    }
    return s;
  }

  long long sum(long long l, long long r) {
    return sum(r) - sum(l);
  }
};

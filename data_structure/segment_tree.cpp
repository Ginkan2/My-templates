// ============================================================
// セグメント木: 1 点を変更・区間の「和」を取得   （ACL: atcoder::segtree）
// ------------------------------------------------------------
// 使い方（区間の最小値の例）:
//   auto op = [](long long a, long long b) { return min(a, b); };  // 2 つをまとめる演算
//   long long e = 1LL << 60;                                     // 単位元（op しても変わらない値）
//   SegTree seg(N, op, e);      // 長さ N、すべて e で初期化（a は vector<long long> でも可）
//   seg.set(p, x);              // a[p] = x
//   seg.get(p);                 // a[p]
//   seg.prod(l, r);             // op(a[l], ..., a[r-1])（半開区間 [l, r)。l == r なら e）
//   seg.all_prod();             // op(a[0], ..., a[N-1])
//   seg.max_right(l, f);        // f(prod(l, r)) が true となる最大の r（二分探索）
//   seg.min_left(r, f);         // f(prod(l, r)) が true となる最小の l
// よく使う op と e:
//   区間の和   : a + b       e = 0
//   区間の最小 : min(a, b)   e = 十分大きい値
//   区間の最大 : max(a, b)   e = 十分小さい値
//   区間の GCD : gcd(a, b)   e = 0
// 計算量: set, prod, max_right, min_left は O(log N)、get, all_prod は O(1)
// 注意: e の型が要素の型になる。long long にしたいときは 0 ではなく 0LL と書く
// ============================================================
template <class S, class Op> struct SegTree {
  long long n, sz;
  Op op;
  S e;
  vector<S> d;

  SegTree(long long n_, Op op_, S e_) : SegTree(vector<S>(n_, e_), op_, e_) {}

  SegTree(const vector<S>& v, Op op_, S e_) : n(v.size()), op(op_), e(e_) {
    sz = 1;
    while(sz < n){
      sz *= 2;
    }
    d.assign(2 * sz, e);
    for(long long i = 0; i < n; i++){
      d[sz + i] = v[i];
    }
    for(long long i = sz - 1; i >= 1; i--){
      d[i] = op(d[2 * i], d[2 * i + 1]);
    }
  }

  void set(long long p, S x) {
    p += sz;
    d[p] = x;
    while(p > 1){
      p /= 2;
      d[p] = op(d[2 * p], d[2 * p + 1]);
    }
  }

  S get(long long p) {
    return d[p + sz];
  }

  S prod(long long l, long long r) {
    S sl = e, sr = e;
    l += sz;
    r += sz;
    while(l < r){
      if(l & 1){
        sl = op(sl, d[l]);
        l++;
      }
      if(r & 1){
        r--;
        sr = op(d[r], sr);
      }
      l /= 2;
      r /= 2;
    }
    return op(sl, sr);
  }

  S all_prod() {
    return d[1];
  }

  template <class F> long long max_right(long long l, F f) {
    if(l == n){
      return n;
    }
    l += sz;
    S sm = e;
    do{
      while(l % 2 == 0){
        l /= 2;
      }
      if(!f(op(sm, d[l]))){
        while(l < sz){
          l = 2 * l;
          if(f(op(sm, d[l]))){
            sm = op(sm, d[l]);
            l++;
          }
        }
        return l - sz;
      }
      sm = op(sm, d[l]);
      l++;
    } while((l & -l) != l);
    return n;
  }

  template <class F> long long min_left(long long r, F f) {
    if(r == 0){
      return 0;
    }
    r += sz;
    S sm = e;
    do{
      r--;
      while(r > 1 && r % 2 == 1){
        r /= 2;
      }
      if(!f(op(d[r], sm))){
        while(r < sz){
          r = 2 * r + 1;
          if(f(op(d[r], sm))){
            sm = op(d[r], sm);
            r--;
          }
        }
        return r + 1 - sz;
      }
      sm = op(d[r], sm);
    } while((r & -r) != r);
    return 0;
  }
};

// ============================================================
// 遅延セグメント木: 区間に一括で操作・区間の「和」を取得  （ACL: atcoder::lazy_segtree）
// ------------------------------------------------------------
// 使い方（区間に足す・区間の最小値の例）:
//   auto op = [](long long a, long long b) { return min(a, b); };       // 2 つをまとめる演算
//   long long e = 1LL << 60;                                          // op の単位元
//   auto mapping = [](long long f, long long x) { return x + f; };    // 値 x に操作 f をした結果
//   auto composition = [](long long f, long long g) { return f + g; };// 操作 g の後に f をするのと同じ操作
//   long long id = 0;                                                 // 何もしない操作
//   LazySegTree seg(N, op, e, mapping, composition, id);   // a は vector<long long> でも可
//   seg.apply(l, r, f);         // i = l 〜 r-1 について a[i] = mapping(f, a[i])
//   seg.apply(p, f);            // a[p] = mapping(f, a[p])
//   seg.prod(l, r);             // op(a[l], ..., a[r-1])（半開区間 [l, r)）
//   seg.all_prod();             // 全体
//   seg.set(p, x);  seg.get(p); // 1 点の変更・取得
//   seg.max_right(l, g);  seg.min_left(r, g);   // セグメント木と同じ二分探索
// よく使う組み合わせ（区間の和を扱うときは、要素に「区間の長さ」も持たせる）:
//   区間加算・区間最小 : 上の例
//   区間変更・区間最小 : mapping = (f == id ? x : f)、composition = (f == id ? g : f)、
//                        id = 使わない値（例 -1）
//   区間加算・区間和   : 要素 = {和, 長さ}、mapping = {和 + f * 長さ, 長さ}、composition = f + g
// 計算量: O(log N)
// 注意: e と id の型がそれぞれ要素と操作の型になる（long long なら 0 ではなく 0LL と書く）
// ============================================================
template <class S, class F, class Op, class Mapping, class Composition> struct LazySegTree {
  long long n, sz, lg;
  Op op;
  S e;
  Mapping mapping;
  Composition composition;
  F id;
  vector<S> d;
  vector<F> lz;

  LazySegTree(long long n_, Op op_, S e_, Mapping m_, Composition c_, F id_)
      : LazySegTree(vector<S>(n_, e_), op_, e_, m_, c_, id_) {}

  LazySegTree(const vector<S>& v, Op op_, S e_, Mapping m_, Composition c_, F id_)
      : n(v.size()), op(op_), e(e_), mapping(m_), composition(c_), id(id_) {
    sz = 1;
    lg = 0;
    while(sz < n){
      sz *= 2;
      lg++;
    }
    d.assign(2 * sz, e);
    lz.assign(sz, id);
    for(long long i = 0; i < n; i++){
      d[sz + i] = v[i];
    }
    for(long long i = sz - 1; i >= 1; i--){
      update(i);
    }
  }

  void update(long long k) {
    d[k] = op(d[2 * k], d[2 * k + 1]);
  }

  void all_apply(long long k, F f) {
    d[k] = mapping(f, d[k]);
    if(k < sz){
      lz[k] = composition(f, lz[k]);
    }
  }

  void push(long long k) {
    all_apply(2 * k, lz[k]);
    all_apply(2 * k + 1, lz[k]);
    lz[k] = id;
  }

  void set(long long p, S x) {
    p += sz;
    for(long long i = lg; i >= 1; i--){
      push(p >> i);
    }
    d[p] = x;
    for(long long i = 1; i <= lg; i++){
      update(p >> i);
    }
  }

  S get(long long p) {
    p += sz;
    for(long long i = lg; i >= 1; i--){
      push(p >> i);
    }
    return d[p];
  }

  S prod(long long l, long long r) {
    if(l == r){
      return e;
    }
    l += sz;
    r += sz;
    for(long long i = lg; i >= 1; i--){
      if(((l >> i) << i) != l){
        push(l >> i);
      }
      if(((r >> i) << i) != r){
        push((r - 1) >> i);
      }
    }
    S sl = e, sr = e;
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

  void apply(long long p, F f) {
    p += sz;
    for(long long i = lg; i >= 1; i--){
      push(p >> i);
    }
    d[p] = mapping(f, d[p]);
    for(long long i = 1; i <= lg; i++){
      update(p >> i);
    }
  }

  void apply(long long l, long long r, F f) {
    if(l == r){
      return;
    }
    l += sz;
    r += sz;
    for(long long i = lg; i >= 1; i--){
      if(((l >> i) << i) != l){
        push(l >> i);
      }
      if(((r >> i) << i) != r){
        push((r - 1) >> i);
      }
    }
    long long l2 = l, r2 = r;
    while(l < r){
      if(l & 1){
        all_apply(l, f);
        l++;
      }
      if(r & 1){
        r--;
        all_apply(r, f);
      }
      l /= 2;
      r /= 2;
    }
    l = l2;
    r = r2;
    for(long long i = 1; i <= lg; i++){
      if(((l >> i) << i) != l){
        update(l >> i);
      }
      if(((r >> i) << i) != r){
        update((r - 1) >> i);
      }
    }
  }

  template <class G> long long max_right(long long l, G g) {
    if(l == n){
      return n;
    }
    l += sz;
    for(long long i = lg; i >= 1; i--){
      push(l >> i);
    }
    S sm = e;
    do{
      while(l % 2 == 0){
        l /= 2;
      }
      if(!g(op(sm, d[l]))){
        while(l < sz){
          push(l);
          l = 2 * l;
          if(g(op(sm, d[l]))){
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

  template <class G> long long min_left(long long r, G g) {
    if(r == 0){
      return 0;
    }
    r += sz;
    for(long long i = lg; i >= 1; i--){
      push((r - 1) >> i);
    }
    S sm = e;
    do{
      r--;
      while(r > 1 && r % 2 == 1){
        r /= 2;
      }
      if(!g(op(d[r], sm))){
        while(r < sz){
          push(r);
          r = 2 * r + 1;
          if(g(op(d[r], sm))){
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

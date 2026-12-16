// ============================================================
// ローリングハッシュ: 部分文字列が等しいかを O(1) で判定
// ------------------------------------------------------------
// 使い方:
//   RollingHash rh(S);
//   rh.get(l, r);                         // S[l..r) のハッシュ値（半開区間）
//   rh.get(a, a + len) == rh.get(b, b + len)   // 2 つの部分文字列が等しいか
//   RollingHash rt(T);                    // 別の文字列どうしでも比べられる
//   rh.get(l, r) == rt.get(l2, r2)
// 計算量: 前計算 O(N)、get は O(1)
// 注意: ごくまれに違う文字列が同じ値になる（mod 2^61 - 1 なので実用上は気にしなくてよい）
// ============================================================
struct RollingHash {
  static const unsigned long long MOD = (1ULL << 61) - 1;
  static inline const unsigned long long base =
      mt19937_64(chrono::steady_clock::now().time_since_epoch().count())() % (MOD - 1000) + 500;
  vector<unsigned long long> h, pw;

  static unsigned long long mul(unsigned long long a, unsigned long long b) {
    __uint128_t c = (__uint128_t)a * b;
    unsigned long long res = (unsigned long long)(c >> 61) + (unsigned long long)(c & MOD);
    if(res >= MOD){
      res -= MOD;
    }
    return res;
  }

  RollingHash(const string& s) {
    long long n = s.size();
    h.assign(n + 1, 0);
    pw.assign(n + 1, 1);
    for(long long i = 0; i < n; i++){
      h[i+1] = mul(h[i], base) + (unsigned char)s[i];
      if(h[i+1] >= MOD){
        h[i+1] -= MOD;
      }
      pw[i+1] = mul(pw[i], base);
    }
  }

  unsigned long long get(long long l, long long r) {
    unsigned long long res = h[r] + MOD - mul(h[l], pw[r - l]);
    if(res >= MOD){
      res -= MOD;
    }
    return res;
  }
};

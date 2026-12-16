// ============================================================
// 整数の小道具
// ------------------------------------------------------------
// 使い方:
//   floor_div(a, b)     : a / b の切り捨て（負の数でも正しく下に丸める）
//   ceil_div(a, b)      : a / b の切り上げ
//   isqrt(n)            : √n の切り捨て（小数の誤差なし）
//   ipow(a, n)          : a の n 乗（mod なし。あふれに注意）
//   ext_gcd(a, b, x, y) : a*x + b*y = gcd(a, b) となる x, y を求め、gcd を返す
//   chinese_remainder(r, m)
//                       : x ≡ r[i] (mod m[i]) をすべて満たす x を {x, lcm} で返す
//                         解がなければ {0, 0}（ACL: atcoder::crt）
//   ※ gcd(a, b) と lcm(a, b) は標準ライブラリにある
// 計算量: isqrt, ipow, ext_gcd は O(log)。chinese_remainder は O(N log)
// ============================================================
// 商と余りから求めるので途中であふれない（b = 0 と LLONG_MIN / -1 は対象外）
long long floor_div(long long a, long long b) {
  long long q = a / b, r = a % b;
  if(r != 0 && ((r < 0) != (b < 0))){
    q--;
  }
  return q;
}

long long ceil_div(long long a, long long b) {
  long long q = a / b, r = a % b;
  if(r != 0 && ((r < 0) == (b < 0))){
    q++;
  }
  return q;
}

long long isqrt(long long n) {
  long long x = sqrtl((long double)n);
  while(x > 0 && (__int128)x * x > n){
    x--;
  }
  while((__int128)(x + 1) * (x + 1) <= n){
    x++;
  }
  return x;
}

long long ipow(long long a, long long n) {
  long long res = 1;
  while(n > 0){
    if(n & 1){
      res *= a;
    }
    n >>= 1;
    if(n > 0){
      a *= a;
    }
  }
  return res;
}

long long ext_gcd(long long a, long long b, long long& x, long long& y) {
  if(b == 0){
    x = 1;
    y = 0;
    return a;
  }
  long long d = ext_gcd(b, a % b, y, x);
  y -= a / b * x;
  return d;
}

pair<long long, long long> chinese_remainder(const vector<long long>& r, const vector<long long>& m) {
  long long r0 = 0, m0 = 1;
  for(long long i = 0; i < (long long)r.size(); i++){
    long long m1 = m[i];
    long long r1 = (r[i] % m1 + m1) % m1;
    if(m0 < m1){
      swap(r0, r1);
      swap(m0, m1);
    }
    if(m0 % m1 == 0){
      if(r0 % m1 != r1){
        return {0, 0};
      }
      continue;
    }
    long long x, y;
    long long g = ext_gcd(m0, m1, x, y);
    if((r1 - r0) % g != 0){
      return {0, 0};
    }
    long long u = m1 / g;
    __int128 t = (__int128)((r1 - r0) / g % u) * (x % u) % u;
    if(t < 0){
      t += u;
    }
    r0 = (long long)(r0 + t * m0);
    m0 *= u;
  }
  return {r0, m0};
}

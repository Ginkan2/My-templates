// ============================================================
// 繰り返し二乗法・モジュラ逆元          （ACL: pow_mod, inv_mod）
// ------------------------------------------------------------
// 使い方:
//   mod_pow(a, n, mod) : a の n 乗を mod で割った余り
//   mod_inv(a, mod)    : a * x ≡ 1 (mod mod) となる x（0 <= x < mod）
//                        mod が素数でなくても、gcd(a, mod) = 1 なら求まる
// 計算量: O(log n), O(log mod)
// 注意: mod は 3 * 10^9 程度まで（それより大きいと掛け算があふれる）
// ============================================================
long long mod_pow(long long a, long long n, long long mod) {
  long long res = 1 % mod;
  a %= mod;
  if(a < 0){
    a += mod;
  }
  while(n > 0){
    if(n & 1){
      res = res * a % mod;
    }
    a = a * a % mod;
    n >>= 1;
  }
  return res;
}

long long mod_inv(long long a, long long mod) {
  a %= mod;
  if(a < 0){
    a += mod;
  }
  long long b = mod, u = 1, v = 0;
  while(b > 0){
    long long t = a / b;
    a -= t * b;
    swap(a, b);
    u -= t * v;
    swap(u, v);
  }
  u %= mod;
  if(u < 0){
    u += mod;
  }
  return u;
}

// ============================================================
// modint（自動で mod を取る整数）        （ACL: modint998244353 など）
// ------------------------------------------------------------
// 使い方:
//   mint a = 5, b = 3;
//   mint c = a * b + 2 - a / b;   // 足し算・引き算・掛け算・割り算がそのまま書ける
//   c += 10;
//   c.pow(n)                      // c の n 乗
//   c.inv()                       // 逆元（mod が素数のとき）
//   c.val()                       // 中身の値（0 <= val < mod）
//   cout << c << endl;            // そのまま出力できる
//   cin >> c;                     // そのまま入力できる
// 計算量: 割り算・inv・pow は O(log)、それ以外は O(1)
// 注意: mod 1000000007 なら下の using を ModInt<1000000007> に変える
//       ACL の main_acl.cpp と一緒に使うと mint の名前がぶつかるので、どちらか一方にする
// ============================================================
template <long long MOD> struct ModInt {
  long long v;

  ModInt(long long x = 0) {
    v = x % MOD;
    if(v < 0){
      v += MOD;
    }
  }

  long long val() const {
    return v;
  }

  ModInt& operator+=(const ModInt& o) {
    v += o.v;
    if(v >= MOD){
      v -= MOD;
    }
    return *this;
  }

  ModInt& operator-=(const ModInt& o) {
    v -= o.v;
    if(v < 0){
      v += MOD;
    }
    return *this;
  }

  ModInt& operator*=(const ModInt& o) {
    v = v * o.v % MOD;
    return *this;
  }

  ModInt& operator/=(const ModInt& o) {
    return *this *= o.inv();
  }

  ModInt operator-() const {
    return ModInt(-v);
  }

  ModInt pow(long long n) const {
    ModInt res = 1, a = *this;
    while(n > 0){
      if(n & 1){
        res *= a;
      }
      a *= a;
      n >>= 1;
    }
    return res;
  }

  ModInt inv() const {
    return pow(MOD - 2);
  }

  friend ModInt operator+(ModInt a, const ModInt& b) { return a += b; }
  friend ModInt operator-(ModInt a, const ModInt& b) { return a -= b; }
  friend ModInt operator*(ModInt a, const ModInt& b) { return a *= b; }
  friend ModInt operator/(ModInt a, const ModInt& b) { return a /= b; }
  friend bool operator==(const ModInt& a, const ModInt& b) { return a.v == b.v; }
  friend bool operator!=(const ModInt& a, const ModInt& b) { return a.v != b.v; }

  friend ostream& operator<<(ostream& os, const ModInt& a) {
    return os << a.v;
  }

  friend istream& operator>>(istream& is, ModInt& a) {
    long long x;
    is >> x;
    a = ModInt(x);
    return is;
  }
};

using mint = ModInt<998244353>;

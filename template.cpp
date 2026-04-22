#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vl = vector<ll>;
using vvi = vector<vector<int>>;
using vvl = vector<vector<ll>>;
using vs = vector<string>;
using vb = vector<bool>;

#define rep(i, n) for (ll i = 0; i < (ll)(n); i++)
#define rep1(i, n) for (ll i = 1; i <= (ll)(n); i++)
#define reps(i, s, n) for (ll i = (ll)(s); i < (ll)(n); i++)
#define rrep(i, n) for (ll i = (ll)(n) - 1; i >= 0; i--)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) ((ll)(x).size())
#define pb push_back
#define eb emplace_back
#define mp make_pair
#define fi first
#define se second

const ll INF = 1LL << 60;
const int IINF = 1 << 30;
const ll MOD = 998244353;
const ll MOD7 = 1000000007;
const int dx[] = {1, 0, -1, 0, 1, 1, -1, -1};
const int dy[] = {0, 1, 0, -1, 1, -1, 1, -1};

template <class T> bool chmax(T& a, const T& b) { if (a < b) { a = b; return true; } return false; }
template <class T> bool chmin(T& a, const T& b) { if (a > b) { a = b; return true; } return false; }

template <class T> istream& operator>>(istream& is, vector<T>& v) { for (auto& x : v) is >> x; return is; }
template <class T> ostream& operator<<(ostream& os, const vector<T>& v) {
    rep(i, sz(v)) { os << v[i]; if (i + 1 < sz(v)) os << ' '; }
    return os;
}

// 繰り返し二乗法
ll modpow(ll a, ll n, ll mod = MOD) {
    ll res = 1;
    a %= mod;
    if (a < 0) a += mod;
    while (n > 0) {
        if (n & 1) res = res * a % mod;
        a = a * a % mod;
        n >>= 1;
    }
    return res;
}

// モジュラ逆元 (mod が素数のとき)
ll modinv(ll a, ll mod = MOD) { return modpow(a, mod - 2, mod); }

// 拡張ユークリッド (ax + by = gcd(a,b))
ll extgcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll g = extgcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}

// 階乗・逆元の前計算 (init_fact() を最初に呼ぶ)
const int MAXN = 2000005;
vector<ll> fact(MAXN), inv_fact(MAXN);
void init_fact(ll mod = MOD) {
    fact[0] = 1;
    for (int i = 1; i < MAXN; i++) fact[i] = fact[i - 1] * i % mod;
    inv_fact[MAXN - 1] = modinv(fact[MAXN - 1], mod);
    for (int i = MAXN - 2; i >= 0; i--) inv_fact[i] = inv_fact[i + 1] * (i + 1) % mod;
}

// 組合せ nCr
ll nCr(int n, int r, ll mod = MOD) {
    if (r < 0 || r > n) return 0;
    return fact[n] * inv_fact[r] % mod * inv_fact[n - r] % mod;
}

// 順列 nPr
ll nPr(int n, int r, ll mod = MOD) {
    if (r < 0 || r > n) return 0;
    return fact[n] * inv_fact[n - r] % mod;
}

// 重複組合せ nHr = (n+r-1)Cr
ll nHr(int n, int r, ll mod = MOD) {
    if (n == 0 && r == 0) return 1;
    if (n <= 0 || r < 0) return 0;
    return nCr(n + r - 1, r, mod);
}

void solve() {

}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

    solve();
    return 0;
}

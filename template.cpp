#include <bits/stdc++.h>
using namespace std;

// ============ マクロ定義 ============
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
#define rep1(i, n) for (int i = 1; i <= (int)(n); i++)
#define rrep(i, n) for (int i = (int)(n) - 1; i >= 0; i--)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) (int)(x).size()
#define pb push_back
#define eb emplace_back
#define fi first
#define se second

// ============ 型定義 ============
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
using vvi = vector<vi>;
using vvll = vector<vll>;
using vpii = vector<pii>;
using vpll = vector<pll>;

// ============ 定数 ============
constexpr int INF = 1e9 + 7;
constexpr ll LINF = 1e18;
constexpr int MOD = 998244353;
// constexpr int MOD = 1e9 + 7;
constexpr ld EPS = 1e-9;
constexpr ld PI = acos(-1);
const int dx[4] = {1, 0, -1, 0};
const int dy[4] = {0, 1, 0, -1};
const int dx8[8] = {1, 1, 0, -1, -1, -1, 0, 1};
const int dy8[8] = {0, 1, 1, 1, 0, -1, -1, -1};

// ============ 入出力高速化 ============
struct FastIO {
    FastIO() {
        cin.tie(nullptr);
        ios::sync_with_stdio(false);
        cout << fixed << setprecision(15);
    }
} fast_io;

// ============ デバッグ用 ============
#ifdef LOCAL
#define debug(...) cerr << "[" << #__VA_ARGS__ << "]: ", debug_out(__VA_ARGS__)
#else
#define debug(...) 42
#endif

template <typename T>
void debug_out(const T& x) { cerr << x << endl; }
template <typename T, typename... Args>
void debug_out(const T& x, const Args&... args) { cerr << x << ", "; debug_out(args...); }

// ============ ユーティリティ関数 ============
template <typename T>
bool chmax(T& a, const T& b) { if (a < b) { a = b; return true; } return false; }
template <typename T>
bool chmin(T& a, const T& b) { if (a > b) { a = b; return true; } return false; }

ll gcd(ll a, ll b) { return b ? gcd(b, a % b) : a; }
ll lcm(ll a, ll b) { return a / gcd(a, b) * b; }

// 繰り返し二乗法
ll modpow(ll a, ll n, ll mod = MOD) {
    ll res = 1;
    a %= mod;
    while (n > 0) {
        if (n & 1) res = res * a % mod;
        a = a * a % mod;
        n >>= 1;
    }
    return res;
}

// モジュラ逆元
ll modinv(ll a, ll mod = MOD) {
    return modpow(a, mod - 2, mod);
}

// ============ グラフ ============
struct Edge {
    int to;
    ll cost;
    Edge(int to, ll cost = 1) : to(to), cost(cost) {}
};
using Graph = vector<vector<Edge>>;

// ============ Union-Find ============
struct UnionFind {
    vector<int> par, rank, siz;

    UnionFind(int n) : par(n), rank(n, 0), siz(n, 1) {
        iota(all(par), 0);
    }

    int root(int x) {
        if (par[x] == x) return x;
        return par[x] = root(par[x]);
    }

    bool unite(int x, int y) {
        x = root(x); y = root(y);
        if (x == y) return false;
        if (rank[x] < rank[y]) swap(x, y);
        par[y] = x;
        siz[x] += siz[y];
        if (rank[x] == rank[y]) rank[x]++;
        return true;
    }

    bool same(int x, int y) {
        return root(x) == root(y);
    }

    int size(int x) {
        return siz[root(x)];
    }
};

// ============ セグメント木 ============
template <typename T>
struct SegmentTree {
    int n;
    vector<T> dat;
    T e;
    function<T(T, T)> op;

    SegmentTree(int n_, T e_, function<T(T, T)> op_) : e(e_), op(op_) {
        n = 1;
        while (n < n_) n *= 2;
        dat.assign(2 * n - 1, e);
    }

    void update(int k, T a) {
        k += n - 1;
        dat[k] = a;
        while (k > 0) {
            k = (k - 1) / 2;
            dat[k] = op(dat[k * 2 + 1], dat[k * 2 + 2]);
        }
    }

    T query(int a, int b, int k = 0, int l = 0, int r = -1) {
        if (r < 0) r = n;
        if (r <= a || b <= l) return e;
        if (a <= l && r <= b) return dat[k];
        T vl = query(a, b, k * 2 + 1, l, (l + r) / 2);
        T vr = query(a, b, k * 2 + 2, (l + r) / 2, r);
        return op(vl, vr);
    }
};

// ============ メイン関数 ============
void solve() {

}

int main() {
    solve();
    return 0;
}

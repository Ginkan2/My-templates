#include <bits/stdc++.h>
using namespace std;

// ============================================================
// 繰り返し二乗法
// 使い方: modpow(2, 10, MOD) => 2^10 mod MOD
// ============================================================
long long modpow(long long a, long long n, long long mod) {
    long long res = 1;
    a %= mod;
    while (n > 0) {
        if (n & 1) res = res * a % mod;
        a = a * a % mod;
        n >>= 1;
    }
    return res;
}

// ============================================================
// モジュラ逆元（素数modの場合）
// 使い方: modinv(3, MOD) => 3の逆元 mod MOD
// ============================================================
long long modinv(long long a, long long mod) {
    return modpow(a, mod - 2, mod);
}

// ============================================================
// GCD（最大公約数）
// 使い方: gcd(12, 18) => 6
// ============================================================
long long gcd(long long a, long long b) {
    return b ? gcd(b, a % b) : a;
}

// ============================================================
// LCM（最小公倍数）
// 使い方: lcm(12, 18) => 36
// ============================================================
long long lcm(long long a, long long b) {
    return a / gcd(a, b) * b;
}

// ============================================================
// 組み合わせ計算（前計算あり）
// 使い方:
//   init_fact();
//   cout << nCr(5, 2) << endl;  // 10
// ============================================================
const int MAXN = 200005;
const long long MOD = 998244353;
long long fact[MAXN], inv_fact[MAXN];

void init_fact() {
    fact[0] = 1;
    for (int i = 1; i < MAXN; i++) {
        fact[i] = fact[i - 1] * i % MOD;
    }
    inv_fact[MAXN - 1] = modinv(fact[MAXN - 1], MOD);
    for (int i = MAXN - 2; i >= 0; i--) {
        inv_fact[i] = inv_fact[i + 1] * (i + 1) % MOD;
    }
}

long long nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] * inv_fact[r] % MOD * inv_fact[n - r] % MOD;
}

long long nPr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] * inv_fact[n - r] % MOD;
}

// ============================================================
// 素数判定
// 使い方: is_prime(17) => true
// ============================================================
bool is_prime(long long n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (long long i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

// ============================================================
// 素因数分解
// 使い方: auto pf = prime_factorize(12);  // {2, 2, 3}
// ============================================================
vector<long long> prime_factorize(long long n) {
    vector<long long> res;
    for (long long i = 2; i * i <= n; i++) {
        while (n % i == 0) {
            res.push_back(i);
            n /= i;
        }
    }
    if (n != 1) res.push_back(n);
    return res;
}

// ============================================================
// 約数列挙
// 使い方: auto divs = divisors(12);  // {1, 2, 3, 4, 6, 12}
// ============================================================
vector<long long> divisors(long long n) {
    vector<long long> res;
    for (long long i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            res.push_back(i);
            if (i != n / i) res.push_back(n / i);
        }
    }
    sort(res.begin(), res.end());
    return res;
}

// ============================================================
// エラトステネスの篩
// 使い方: auto primes = sieve(100);  // 100以下の素数リスト
// ============================================================
vector<int> sieve(int n) {
    vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= n; i++) {
        if (is_prime[i]) {
            for (int j = i * i; j <= n; j += i) {
                is_prime[j] = false;
            }
        }
    }
    vector<int> primes;
    for (int i = 2; i <= n; i++) {
        if (is_prime[i]) primes.push_back(i);
    }
    return primes;
}

// ============================================================
// Union-Find（素集合データ構造）
// 使い方:
//   UnionFind uf(n);
//   uf.unite(0, 1);
//   if (uf.same(0, 1)) { ... }
// ============================================================
struct UnionFind {
    vector<int> par, rank, siz;

    UnionFind(int n) : par(n), rank(n, 0), siz(n, 1) {
        iota(par.begin(), par.end(), 0);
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

// ============================================================
// セグメント木
// 使い方:
//   SegmentTree<long long> seg(n, 0, [](long long a, long long b){ return a + b; });
//   seg.update(i, x);
//   cout << seg.query(l, r) << endl;
// ============================================================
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

// ============================================================
// Fenwick Tree (Binary Indexed Tree)
// 使い方:
//   FenwickTree<long long> bit(n);
//   bit.add(i, x);  // i番目にxを加算
//   cout << bit.sum(l, r) << endl;  // [l, r)の和
// ============================================================
template <typename T>
struct FenwickTree {
    int n;
    vector<T> dat;

    FenwickTree(int n_) : n(n_), dat(n_ + 1, 0) {}

    void add(int i, T x) {
        i++;  // 1-indexed
        while (i <= n) {
            dat[i] += x;
            i += i & -i;
        }
    }

    T sum(int i) {  // [0, i)
        T res = 0;
        while (i > 0) {
            res += dat[i];
            i -= i & -i;
        }
        return res;
    }

    T sum(int l, int r) {  // [l, r)
        return sum(r) - sum(l);
    }
};

// ============================================================
// ダイクストラ法
// 使い方:
//   vector<vector<pair<int, long long>>> graph(n);
//   graph[from].push_back({to, cost});
//   auto dist = dijkstra(graph, start);
// ============================================================
vector<long long> dijkstra(const vector<vector<pair<int, long long>>>& graph, int start) {
    int n = graph.size();
    vector<long long> dist(n, LLONG_MAX);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        auto [d, v] = pq.top(); pq.pop();
        if (dist[v] < d) continue;

        for (auto [to, cost] : graph[v]) {
            if (dist[v] + cost < dist[to]) {
                dist[to] = dist[v] + cost;
                pq.push({dist[to], to});
            }
        }
    }

    return dist;
}

// ============================================================
// 幅優先探索（BFS）
// 使い方:
//   vector<vector<int>> graph(n);
//   graph[from].push_back(to);
//   auto dist = bfs(graph, start);
// ============================================================
vector<int> bfs(const vector<vector<int>>& graph, int start) {
    int n = graph.size();
    vector<int> dist(n, -1);
    queue<int> que;

    dist[start] = 0;
    que.push(start);

    while (!que.empty()) {
        int v = que.front(); que.pop();
        for (int to : graph[v]) {
            if (dist[to] == -1) {
                dist[to] = dist[v] + 1;
                que.push(to);
            }
        }
    }

    return dist;
}

// ============================================================
// 深さ優先探索（DFS）- トポロジカルソート
// 使い方:
//   vector<vector<int>> graph(n);
//   auto topo = topological_sort(graph);
// ============================================================
vector<int> topological_sort(const vector<vector<int>>& graph) {
    int n = graph.size();
    vector<int> indeg(n, 0);

    for (int i = 0; i < n; i++) {
        for (int to : graph[i]) indeg[to]++;
    }

    queue<int> que;
    for (int i = 0; i < n; i++) {
        if (indeg[i] == 0) que.push(i);
    }

    vector<int> res;
    while (!que.empty()) {
        int v = que.front(); que.pop();
        res.push_back(v);
        for (int to : graph[v]) {
            indeg[to]--;
            if (indeg[to] == 0) que.push(to);
        }
    }

    return res;
}

// ============================================================
// 累積和（2次元）
// 使い方:
//   CumulativeSum2D cs(grid);
//   cout << cs.query(y1, x1, y2, x2) << endl;  // [y1, y2) x [x1, x2)
// ============================================================
struct CumulativeSum2D {
    vector<vector<long long>> sum;

    CumulativeSum2D(const vector<vector<long long>>& grid) {
        int h = grid.size(), w = grid[0].size();
        sum.assign(h + 1, vector<long long>(w + 1, 0));

        for (int i = 0; i < h; i++) {
            for (int j = 0; j < w; j++) {
                sum[i + 1][j + 1] = sum[i][j + 1] + sum[i + 1][j] - sum[i][j] + grid[i][j];
            }
        }
    }

    long long query(int y1, int x1, int y2, int x2) {
        return sum[y2][x2] - sum[y1][x2] - sum[y2][x1] + sum[y1][x1];
    }
};

// ============================================================
// ローリングハッシュ
// 使い方:
//   RollingHash rh(s);
//   if (rh.get(l1, r1) == rh.get(l2, r2)) { ... }
// ============================================================
struct RollingHash {
    static const long long base = 1e9 + 7;
    static const long long mod = 1e9 + 9;
    vector<long long> hash, power;

    RollingHash(const string& s) {
        int n = s.size();
        hash.assign(n + 1, 0);
        power.assign(n + 1, 1);

        for (int i = 0; i < n; i++) {
            hash[i + 1] = (hash[i] * base + s[i]) % mod;
            power[i + 1] = power[i] * base % mod;
        }
    }

    long long get(int l, int r) {  // [l, r)
        long long res = (hash[r] - hash[l] * power[r - l]) % mod;
        return (res + mod) % mod;
    }
};

int main() {

    return 0;
}

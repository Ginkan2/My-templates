#!/usr/bin/env python3
import sys
from collections import defaultdict, deque, Counter
from itertools import combinations, permutations, accumulate, product
from bisect import bisect_left, bisect_right
from heapq import heappush, heappop, heapify
from math import gcd, sqrt, ceil, floor
from functools import reduce, lru_cache

# ============ 入力関数 ============
def input(): return sys.stdin.readline().rstrip()
def INT(): return int(input())
def MAP(): return map(int, input().split())
def LIST(): return list(MAP())
def TUPLE(): return tuple(MAP())
def GRID(n): return [LIST() for _ in range(n)]
def GRID_S(n): return [list(input()) for _ in range(n)]

# ============ 定数 ============
INF = float('inf')
MOD = 998244353
# MOD = 10**9 + 7

# ============ ユーティリティ関数 ============
def lcm(a, b):
    """最小公倍数"""
    return a * b // gcd(a, b)

def divisors(n):
    """約数列挙"""
    res = []
    for i in range(1, int(sqrt(n)) + 1):
        if n % i == 0:
            res.append(i)
            if i != n // i:
                res.append(n // i)
    return sorted(res)

def prime_factorize(n):
    """素因数分解"""
    res = []
    while n % 2 == 0:
        res.append(2)
        n //= 2
    f = 3
    while f * f <= n:
        if n % f == 0:
            res.append(f)
            n //= f
        else:
            f += 2
    if n != 1:
        res.append(n)
    return res

def is_prime(n):
    """素数判定"""
    if n <= 1:
        return False
    if n == 2:
        return True
    if n % 2 == 0:
        return False
    for i in range(3, int(sqrt(n)) + 1, 2):
        if n % i == 0:
            return False
    return True

def modpow(a, n, mod=MOD):
    """繰り返し二乗法"""
    res = 1
    a %= mod
    while n > 0:
        if n & 1:
            res = res * a % mod
        a = a * a % mod
        n >>= 1
    return res

def modinv(a, mod=MOD):
    """モジュラ逆元（素数MODの場合）"""
    return modpow(a, mod - 2, mod)

# ============ 組み合わせ計算 ============
class Combination:
    def __init__(self, n_max, mod=MOD):
        self.mod = mod
        self.fac = [1] * (n_max + 1)
        self.inv = [1] * (n_max + 1)

        for i in range(1, n_max + 1):
            self.fac[i] = self.fac[i - 1] * i % mod

        self.inv[n_max] = modinv(self.fac[n_max], mod)
        for i in range(n_max - 1, -1, -1):
            self.inv[i] = self.inv[i + 1] * (i + 1) % mod

    def C(self, n, r):
        """nCr"""
        if r < 0 or r > n:
            return 0
        return self.fac[n] * self.inv[r] % self.mod * self.inv[n - r] % self.mod

    def P(self, n, r):
        """nPr"""
        if r < 0 or r > n:
            return 0
        return self.fac[n] * self.inv[n - r] % self.mod

    def H(self, n, r):
        """重複組み合わせ nHr"""
        return self.C(n + r - 1, r)

# ============ Union-Find ============
class UnionFind:
    def __init__(self, n):
        self.par = list(range(n))
        self.rank = [0] * n
        self.siz = [1] * n

    def root(self, x):
        if self.par[x] == x:
            return x
        self.par[x] = self.root(self.par[x])
        return self.par[x]

    def unite(self, x, y):
        x = self.root(x)
        y = self.root(y)
        if x == y:
            return False
        if self.rank[x] < self.rank[y]:
            x, y = y, x
        self.par[y] = x
        self.siz[x] += self.siz[y]
        if self.rank[x] == self.rank[y]:
            self.rank[x] += 1
        return True

    def same(self, x, y):
        return self.root(x) == self.root(y)

    def size(self, x):
        return self.siz[self.root(x)]

# ============ セグメント木 ============
class SegmentTree:
    def __init__(self, n, e, op):
        self.n = 1
        while self.n < n:
            self.n *= 2
        self.e = e
        self.op = op
        self.dat = [e] * (2 * self.n - 1)

    def update(self, k, a):
        k += self.n - 1
        self.dat[k] = a
        while k > 0:
            k = (k - 1) // 2
            self.dat[k] = self.op(self.dat[k * 2 + 1], self.dat[k * 2 + 2])

    def query(self, a, b, k=0, l=0, r=-1):
        if r < 0:
            r = self.n
        if r <= a or b <= l:
            return self.e
        if a <= l and r <= b:
            return self.dat[k]
        vl = self.query(a, b, k * 2 + 1, l, (l + r) // 2)
        vr = self.query(a, b, k * 2 + 2, (l + r) // 2, r)
        return self.op(vl, vr)

# ============ ダイクストラ法 ============
def dijkstra(graph, start):
    """ダイクストラ法
    graph: 隣接リスト[(to, cost), ...]
    start: 始点
    return: startからの最短距離のリスト
    """
    n = len(graph)
    dist = [INF] * n
    dist[start] = 0
    hq = [(0, start)]

    while hq:
        d, v = heappop(hq)
        if dist[v] < d:
            continue
        for to, cost in graph[v]:
            if dist[v] + cost < dist[to]:
                dist[to] = dist[v] + cost
                heappush(hq, (dist[to], to))

    return dist

# ============ 幅優先探索 ============
def bfs(graph, start):
    """幅優先探索
    graph: 隣接リスト
    start: 始点
    return: startからの距離のリスト
    """
    n = len(graph)
    dist = [-1] * n
    dist[start] = 0
    que = deque([start])

    while que:
        v = que.popleft()
        for nv in graph[v]:
            if dist[nv] == -1:
                dist[nv] = dist[v] + 1
                que.append(nv)

    return dist

# ============ グリッド探索 ============
def grid_bfs(grid, start_y, start_x):
    """グリッド上での幅優先探索
    grid: グリッド（2次元リスト）
    start_y, start_x: 始点座標
    return: 始点からの距離のグリッド
    """
    H, W = len(grid), len(grid[0])
    dist = [[-1] * W for _ in range(H)]
    dist[start_y][start_x] = 0
    que = deque([(start_y, start_x)])

    dy = [0, 1, 0, -1]
    dx = [1, 0, -1, 0]

    while que:
        y, x = que.popleft()
        for i in range(4):
            ny, nx = y + dy[i], x + dx[i]
            if 0 <= ny < H and 0 <= nx < W and grid[ny][nx] != '#' and dist[ny][nx] == -1:
                dist[ny][nx] = dist[y][x] + 1
                que.append((ny, nx))

    return dist

# ============ メイン関数 ============
def solve():
    pass

if __name__ == "__main__":
    solve()

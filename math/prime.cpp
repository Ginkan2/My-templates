// ============================================================
// 素数・約数
// ------------------------------------------------------------
// 使い方:
//   is_prime(n)          : n が素数なら true                       O(√n)
//   is_prime_fast(n)     : n が素数なら true（10^18 まで高速）      O(log n)
//   sieve(n)             : 長さ n+1 の表。sieve(n)[i] は i が素数か  O(n log log n)
//   primes_up_to(n)      : n 以下の素数の一覧（昇順）
//   prime_factorize(n)   : 素因数分解。{素因数, 個数} の一覧
//                          例: 360 → {{2, 3}, {3, 2}, {5, 1}}       O(√n)
//   divisors(n)          : n の約数の一覧（昇順）                    O(√n)
//   SmallestPrimeFactor spf(N);   // N 以下の数をたくさん素因数分解するとき
//   spf.factorize(x)     : x (<= N) の素因数分解（形式は prime_factorize と同じ） O(log x)
// ============================================================
bool is_prime(long long n) {
  if(n < 2){
    return false;
  }
  for(long long i = 2; i * i <= n; i++){
    if(n % i == 0){
      return false;
    }
  }
  return true;
}

// ミラー・ラビン判定法（long long の範囲で正確）
bool is_prime_fast(long long n) {
  if(n < 2){
    return false;
  }
  for(long long p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}){
    if(n % p == 0){
      return n == p;
    }
  }
  auto mul = [&](long long a, long long b) {
    return (long long)((__int128)a * b % n);
  };
  auto power = [&](long long a, long long e) {
    long long res = 1;
    a %= n;
    while(e > 0){
      if(e & 1){
        res = mul(res, a);
      }
      a = mul(a, a);
      e >>= 1;
    }
    return res;
  };
  long long d = n - 1, s = 0;
  while(d % 2 == 0){
    d /= 2;
    s++;
  }
  for(long long a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}){
    if(a % n == 0){
      continue;
    }
    long long x = power(a, d);
    if(x == 1 || x == n - 1){
      continue;
    }
    bool composite = true;
    for(long long i = 1; i < s; i++){
      x = mul(x, x);
      if(x == n - 1){
        composite = false;
        break;
      }
    }
    if(composite){
      return false;
    }
  }
  return true;
}

vector<bool> sieve(long long n) {
  vector<bool> is(n + 1, true);
  is[0] = false;
  if(n >= 1){
    is[1] = false;
  }
  for(long long i = 2; i * i <= n; i++){
    if(!is[i]){
      continue;
    }
    for(long long j = i * i; j <= n; j += i){
      is[j] = false;
    }
  }
  return is;
}

vector<long long> primes_up_to(long long n) {
  vector<bool> is = sieve(n);
  vector<long long> res;
  for(long long i = 2; i <= n; i++){
    if(is[i]){
      res.push_back(i);
    }
  }
  return res;
}

vector<pair<long long, long long>> prime_factorize(long long n) {
  vector<pair<long long, long long>> res;
  for(long long p = 2; p * p <= n; p++){
    if(n % p != 0){
      continue;
    }
    long long cnt = 0;
    while(n % p == 0){
      n /= p;
      cnt++;
    }
    res.push_back({p, cnt});
  }
  if(n != 1){
    res.push_back({n, 1});
  }
  return res;
}

vector<long long> divisors(long long n) {
  vector<long long> small, large;
  for(long long i = 1; i * i <= n; i++){
    if(n % i != 0){
      continue;
    }
    small.push_back(i);
    if(i != n / i){
      large.push_back(n / i);
    }
  }
  for(long long i = (long long)large.size() - 1; i >= 0; i--){
    small.push_back(large[i]);
  }
  return small;
}

struct SmallestPrimeFactor {
  vector<long long> spf;  // spf[x] = x の最小の素因数

  SmallestPrimeFactor(long long n) : spf(n + 1) {
    for(long long i = 0; i <= n; i++){
      spf[i] = i;
    }
    for(long long i = 2; i * i <= n; i++){
      if(spf[i] != i){
        continue;
      }
      for(long long j = i * i; j <= n; j += i){
        if(spf[j] == j){
          spf[j] = i;
        }
      }
    }
  }

  vector<pair<long long, long long>> factorize(long long x) {
    vector<pair<long long, long long>> res;
    while(x > 1){
      long long p = spf[x], cnt = 0;
      while(x % p == 0){
        x /= p;
        cnt++;
      }
      res.push_back({p, cnt});
    }
    return res;
  }
};

// ============================================================
// 組合せ nCr・順列 nPr・重複組合せ nHr（mod 付き、ACL なし版）
// ------------------------------------------------------------
// 使い方:
//   nCr(5, 2)   // 10   n 個から r 個選ぶ
//   nPr(5, 2)   // 20   n 個から r 個選んで並べる
//   nHr(3, 2)   // 6    n 種類から重複を許して r 個選ぶ
//   fact(5)     // 120  n!
//   fact_inv(n) //      n! の逆元
//   ※ 階乗の表は必要な大きさまで自動で作られる（初期化の呼び出しも上限の指定も不要）
//   ※ r < 0 や r > n のときは 0 を返す
// 計算量: 表を作る部分は合計 O(n)、そのあと 1 回 O(1)
// 注意: MOD は素数にすること。n は MOD 未満であること（MOD 以上を渡すと assert で止まる）
//       ACL を使うなら combination_acl.cpp を使う（このファイルとどちらか一方）
// ============================================================
const long long MOD = 998244353;  // 1000000007 の問題ならここを変える

vector<long long> fact_table = {1}, fact_inv_table = {1};

long long comb_pow(long long a, long long n) {
  long long res = 1;
  a %= MOD;
  while(n > 0){
    if(n & 1){
      res = res * a % MOD;
    }
    a = a * a % MOD;
    n >>= 1;
  }
  return res;
}

// 階乗の表を n まで用意する（普段は自動で呼ばれる）
void comb_reserve(long long n) {
  assert(n < MOD);   // n >= MOD だと MOD で割った余りが正しく求まらない
  long long old = fact_table.size();
  if(n < old){
    return;
  }
  long long m = min(MOD, max(n + 1, old * 2));   // MOD! 以降は 0 になるので MOD-1 までで止める
  fact_table.resize(m);
  fact_inv_table.resize(m);
  for(long long i = old; i < m; i++){
    fact_table[i] = fact_table[i-1] * i % MOD;
  }
  fact_inv_table[m-1] = comb_pow(fact_table[m-1], MOD - 2);
  for(long long i = m - 1; i > old; i--){
    fact_inv_table[i-1] = fact_inv_table[i] * i % MOD;
  }
}

long long fact(long long n) {
  comb_reserve(n);
  return fact_table[n];
}

long long fact_inv(long long n) {
  comb_reserve(n);
  return fact_inv_table[n];
}

long long nCr(long long n, long long r) {
  if(n < 0 || r < 0 || r > n){
    return 0;
  }
  comb_reserve(n);
  return fact_table[n] * fact_inv_table[r] % MOD * fact_inv_table[n-r] % MOD;
}

long long nPr(long long n, long long r) {
  if(n < 0 || r < 0 || r > n){
    return 0;
  }
  comb_reserve(n);
  return fact_table[n] * fact_inv_table[n-r] % MOD;
}

long long nHr(long long n, long long r) {
  if(n == 0 && r == 0){
    return 1;
  }
  return nCr(n + r - 1, r);
}

// ------------------------------------------------------------
// おまけ: パスカルの三角形（mod なしで正確な値が欲しいとき / mod が素数でないとき）
//   auto C = pascal(60);  C[n][r] が nCr（n <= 66 までなら long long に収まる）
// ------------------------------------------------------------
vector<vector<long long>> pascal(long long n) {
  vector<vector<long long>> C(n + 1, vector<long long>(n + 1, 0));
  for(long long i = 0; i <= n; i++){
    C[i][0] = 1;
    for(long long j = 1; j <= i; j++){
      C[i][j] = C[i-1][j-1] + C[i-1][j];
    }
  }
  return C;
}

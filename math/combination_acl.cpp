// ============================================================
// 組合せ nCr・順列 nPr・重複組合せ nHr（ACL の modint 版）
// ------------------------------------------------------------
// 前提: template/main_acl.cpp を使う（#include <atcoder/all> と using mint = ... が必要）
// 使い方:
//   nCr(5, 2).val()   // 10   n 個から r 個選ぶ
//   nPr(5, 2).val()   // 20   n 個から r 個選んで並べる
//   nHr(3, 2).val()   // 6    n 種類から重複を許して r 個選ぶ
//   fact(5).val()     // 120  n!
//   fact_inv(n)       //      n! の逆元
//   ※ 返り値は mint なので、そのまま足し算・掛け算に使える
//   ※ 階乗の表は必要な大きさまで自動で作られる（初期化の呼び出しも上限の指定も不要）
//   ※ r < 0 や r > n のときは 0 を返す
// 計算量: 表を作る部分は合計 O(n)、そのあと 1 回 O(1)
// 注意: mod は素数にすること。n は mod 未満であること（mod 以上を渡すと assert で止まる）
//       combination.cpp（ACL なし版）とどちらか一方だけ使う
// ============================================================
vector<mint> fact_table = {1}, fact_inv_table = {1};

// 階乗の表を n まで用意する（普段は自動で呼ばれる）
void comb_reserve(long long n) {
  long long mod = mint::mod();
  assert(n < mod);   // n >= mod だと mod で割った余りが正しく求まらない
  long long old = fact_table.size();
  if(n < old){
    return;
  }
  long long m = min(mod, max(n + 1, old * 2));   // mod! 以降は 0 になるので mod-1 までで止める
  fact_table.resize(m);
  fact_inv_table.resize(m);
  for(long long i = old; i < m; i++){
    fact_table[i] = fact_table[i-1] * i;
  }
  fact_inv_table[m-1] = fact_table[m-1].inv();
  for(long long i = m - 1; i > old; i--){
    fact_inv_table[i-1] = fact_inv_table[i] * i;
  }
}

mint fact(long long n) {
  comb_reserve(n);
  return fact_table[n];
}

mint fact_inv(long long n) {
  comb_reserve(n);
  return fact_inv_table[n];
}

mint nCr(long long n, long long r) {
  if(n < 0 || r < 0 || r > n){
    return 0;
  }
  comb_reserve(n);
  return fact_table[n] * fact_inv_table[r] * fact_inv_table[n-r];
}

mint nPr(long long n, long long r) {
  if(n < 0 || r < 0 || r > n){
    return 0;
  }
  comb_reserve(n);
  return fact_table[n] * fact_inv_table[n-r];
}

mint nHr(long long n, long long r) {
  if(n == 0 && r == 0){
    return 1;
  }
  return nCr(n + r - 1, r);
}

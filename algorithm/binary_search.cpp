// ============================================================
// 二分探索（答えで二分探索するとき）
// ------------------------------------------------------------
// 使い方（整数）:
//   check(ok) が true、check(ng) が false になるように ok と ng を決めて呼ぶ。
//   返り値は check が true になる側の境界の値。
//   long long x = binary_search_int(0, 1000000001, [&](long long x) {
//     return x * x <= N;          // 例: x^2 <= N となる最大の x
//   });
//   ※ 最小の x を求めたいときは ok を大きい側、ng を小さい側にする
// 使い方（実数）:
//   double x = binary_search_real(0.0, 100.0, [&](double x) { return x * x <= 2.0; });
// 計算量: 整数は O(log(範囲))、実数は 100 回の繰り返し
// メモ（ソート済みの vector a での個数）:
//   lower_bound(a.begin(), a.end(), x) - a.begin()   // x 未満の個数
//   upper_bound(a.begin(), a.end(), x) - a.begin()   // x 以下の個数
// ============================================================
template <class F> long long binary_search_int(long long ok, long long ng, F check) {
  while(abs(ok - ng) > 1){
    long long mid = ok + (ng - ok) / 2;
    if(check(mid)){
      ok = mid;
    }
    else{
      ng = mid;
    }
  }
  return ok;
}

template <class F> double binary_search_real(double ok, double ng, F check, long long iter = 100) {
  for(long long i = 0; i < iter; i++){
    double mid = (ok + ng) / 2;
    if(check(mid)){
      ok = mid;
    }
    else{
      ng = mid;
    }
  }
  return ok;
}

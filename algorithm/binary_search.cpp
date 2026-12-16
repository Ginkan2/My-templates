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
// 注意: 整数版は std::midpoint を使うので C++20 以降が必要（AtCoder の C++23 なら使える）
// メモ（ソート済みの vector a での個数）:
//   lower_bound(a.begin(), a.end(), x) - a.begin()   // x 未満の個数
//   upper_bound(a.begin(), a.end(), x) - a.begin()   // x 以下の個数
// ============================================================
// midpoint(ok, ng) は ok と ng の真ん中（ok 側に丸める。範囲が広くてもあふれない）
template <class F> long long binary_search_int(long long ok, long long ng, F check) {
  while(midpoint(ok, ng) != ok){
    long long mid = midpoint(ok, ng);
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

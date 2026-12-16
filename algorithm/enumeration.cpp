// ============================================================
// 全探索（組合せ・直積の列挙）と、よく使う全探索の書き方
// ------------------------------------------------------------
// 使い方:
//   for_each_combination(N, K, [&](const vector<long long>& c) {
//     // c = 0 〜 N-1 から選んだ K 個の番号（昇順）。辞書順に nCk 通りすべて呼ばれる
//   });
//   for_each_product(N, B, [&](const vector<long long>& c) {
//     // c = 長さ N で、各要素が 0 〜 B-1 の列。B^N 通りすべて呼ばれる
//     // 例: N 人をそれぞれ 3 つのチームのどれかに入れる（B = 3）
//   });
// 計算量: 呼ばれる回数 × (N または K)
// ------------------------------------------------------------
// メモ: bit 全探索（N 個それぞれ選ぶ / 選ばない）
//   for(long long bit = 0; bit < (1LL << N); bit++){
//     for(long long i = 0; i < N; i++){
//       if(bit & (1LL << i)){ ... }   // i 番目を選んでいる
//     }
//   }
// メモ: 順列全探索（N! 通り）
//   vector<long long> p(N);
//   for(long long i = 0; i < N; i++){ p[i] = i; }
//   do{
//     ...
//   } while(next_permutation(p.begin(), p.end()));
// メモ: 集合 mask の部分集合をすべて（空集合以外）
//   for(long long sub = mask; sub > 0; sub = (sub - 1) & mask){ ... }
// ============================================================
template <class F> void for_each_combination(long long n, long long k, F f) {
  if(k < 0 || k > n){
    return;
  }
  vector<long long> c(k);
  for(long long i = 0; i < k; i++){
    c[i] = i;
  }
  while(true){
    f(c);
    long long i = k - 1;
    while(i >= 0 && c[i] == n - k + i){
      i--;
    }
    if(i < 0){
      break;
    }
    c[i]++;
    for(long long j = i + 1; j < k; j++){
      c[j] = c[j-1] + 1;
    }
  }
}

template <class F> void for_each_product(long long n, long long b, F f) {
  if(b <= 0){
    return;
  }
  vector<long long> c(n, 0);
  while(true){
    f(c);
    long long i = n - 1;
    while(i >= 0 && c[i] == b - 1){
      c[i] = 0;
      i--;
    }
    if(i < 0){
      break;
    }
    c[i]++;
  }
}

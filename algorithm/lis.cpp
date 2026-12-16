// ============================================================
// 最長増加部分列（LIS）
// ------------------------------------------------------------
// 使い方:
//   lis_length(a);              // 狭義単調増加（a[i] < a[j]）な部分列の最長の長さ
//   lis_length(a, false);       // 広義単調増加（a[i] <= a[j]、同じ値を許す）
//   lis_restore(a);             // 最長の部分列そのもの（添字の列。狭義単調増加）
// 例: a = {3, 1, 4, 1, 5, 9, 2, 6} → lis_length = 4（例 {1, 4, 5, 9}）
// 計算量: O(N log N)
// ============================================================
long long lis_length(const vector<long long>& a, bool strict = true) {
  vector<long long> dp;   // dp[k] = 長さ k+1 の増加部分列の最後の値の最小値
  for(long long x : a){
    auto it = strict ? lower_bound(dp.begin(), dp.end(), x) : upper_bound(dp.begin(), dp.end(), x);
    if(it == dp.end()){
      dp.push_back(x);
    }
    else{
      *it = x;
    }
  }
  return dp.size();
}

vector<long long> lis_restore(const vector<long long>& a) {
  long long n = a.size();
  vector<long long> dp, dp_id, prev(n, -1);
  for(long long i = 0; i < n; i++){
    long long k = lower_bound(dp.begin(), dp.end(), a[i]) - dp.begin();
    if(k == (long long)dp.size()){
      dp.push_back(a[i]);
      dp_id.push_back(i);
    }
    else{
      dp[k] = a[i];
      dp_id[k] = i;
    }
    if(k > 0){
      prev[i] = dp_id[k-1];
    }
  }
  vector<long long> res;
  if(dp_id.empty()){
    return res;
  }
  for(long long i = dp_id.back(); i != -1; i = prev[i]){
    res.push_back(i);
  }
  reverse(res.begin(), res.end());
  return res;
}

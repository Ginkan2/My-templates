// ============================================================
// ランレングス圧縮: 同じ文字が続く部分を {文字, 個数} にまとめる
// ------------------------------------------------------------
// 使い方:
//   auto rl = run_length("aaabbc");   // {{'a', 3}, {'b', 2}, {'c', 1}}
//   for(auto [c, cnt] : rl){ ... }
// 計算量: O(N)
// ============================================================
vector<pair<char, long long>> run_length(const string& s) {
  vector<pair<char, long long>> res;
  for(char c : s){
    if(!res.empty() && res.back().first == c){
      res.back().second++;
    }
    else{
      res.push_back({c, 1});
    }
  }
  return res;
}

// ============================================================
// Z アルゴリズム: 各位置から始まる部分が、先頭と何文字一致するか  （ACL: atcoder::z_algorithm）
// ------------------------------------------------------------
// 使い方:
//   vector<long long> z = z_function(S);
//   z[i] = S と S[i..] の先頭から一致する文字数（z[0] = |S|）
// 例: 文字列 S の中にパターン P が現れる位置をすべて探す
//   string T = P + '$' + S;            // '$' は P にも S にも出てこない文字
//   auto z = z_function(T);
//   for(long long i = 0; i < (long long)S.size(); i++){
//     if(z[P.size() + 1 + i] >= (long long)P.size()){ ... }   // S[i..] が P で始まる
//   }
// 計算量: O(N)
// ============================================================
vector<long long> z_function(const string& s) {
  long long n = s.size();
  vector<long long> z(n, 0);
  if(n == 0){
    return z;
  }
  z[0] = n;
  long long l = 0, r = 0;
  for(long long i = 1; i < n; i++){
    if(i < r){
      z[i] = min(r - i, z[i - l]);
    }
    while(i + z[i] < n && s[z[i]] == s[i + z[i]]){
      z[i]++;
    }
    if(i + z[i] > r){
      l = i;
      r = i + z[i];
    }
  }
  return z;
}

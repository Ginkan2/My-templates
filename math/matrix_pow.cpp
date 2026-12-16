// ============================================================
// 行列の掛け算・累乗（mod 付き）
// ------------------------------------------------------------
// 使い方（フィボナッチ数 F(n) mod 998244353 の例）:
//   Matrix A = {{1, 1}, {1, 0}};
//   Matrix B = mat_pow(A, n, 998244353);
//   long long fib = B[0][1];          // F(0) = 0, F(1) = 1, F(2) = 1, ...
//   mat_mul(A, B, mod)                // 行列の積 A * B
// 計算量: K 行 K 列の行列で、mat_mul は O(K^3)、mat_pow は O(K^3 log n)
// 注意: mod は 3 * 10^9 程度まで
// ============================================================
using Matrix = vector<vector<long long>>;

Matrix mat_mul(const Matrix& A, const Matrix& B, long long mod) {
  long long n = A.size(), m = B[0].size(), k = B.size();
  Matrix C(n, vector<long long>(m, 0));
  for(long long i = 0; i < n; i++){
    for(long long l = 0; l < k; l++){
      if(A[i][l] == 0){
        continue;
      }
      for(long long j = 0; j < m; j++){
        C[i][j] = (C[i][j] + A[i][l] * B[l][j]) % mod;
      }
    }
  }
  return C;
}

Matrix mat_pow(Matrix A, long long n, long long mod) {
  long long k = A.size();
  Matrix res(k, vector<long long>(k, 0));
  for(long long i = 0; i < k; i++){
    res[i][i] = 1 % mod;
  }
  while(n > 0){
    if(n & 1){
      res = mat_mul(res, A, mod);
    }
    A = mat_mul(A, A, mod);
    n >>= 1;
  }
  return res;
}

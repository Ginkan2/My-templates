// ============================================================
// よく使う定数・小道具
// ------------------------------------------------------------
// 使い方:
//   INF                 : 十分大きい値（2 つ足してもあふれない）
//   chmin(a, b)         : b < a なら a = b にして true を返す
//   chmax(a, b)         : a < b なら a = b にして true を返す
//   dx[k], dy[k]        : グリッドの 4 方向（下・右・上・左）
//   dx8[k], dy8[k]      : 斜めを含む 8 方向
//   in_grid(x, y, H, W) : (x, y) が H 行 W 列のグリッドの中なら true
//   print_yes_no(f)     : f が true なら "Yes"、false なら "No" を出力
// ============================================================
const long long INF = 1LL << 60;

template <class T, class U> bool chmin(T& a, const U& b) {
  if(b < a){
    a = b;
    return true;
  }
  return false;
}

template <class T, class U> bool chmax(T& a, const U& b) {
  if(a < b){
    a = b;
    return true;
  }
  return false;
}

const long long dx[4] = {1, 0, -1, 0};
const long long dy[4] = {0, 1, 0, -1};
const long long dx8[8] = {1, 1, 0, -1, -1, -1, 0, 1};
const long long dy8[8] = {0, 1, 1, 1, 0, -1, -1, -1};

bool in_grid(long long x, long long y, long long H, long long W) {
  return 0 <= x && x < H && 0 <= y && y < W;
}

void print_yes_no(bool f) {
  cout << (f ? "Yes" : "No") << endl;
}

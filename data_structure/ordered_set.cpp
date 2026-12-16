// ============================================================
// 順序付き集合（k 番目の要素・x 未満の個数を O(log N) で求められる set）
// ------------------------------------------------------------
// 使い方:
//   ordered_set<long long> s;
//   s.insert(x);  s.erase(x);  s.count(x);   // 普通の set と同じ操作
//   *s.find_by_order(k);       // 小さい方から k 番目（0 始まり）の要素
//   s.order_of_key(x);         // x 未満の要素の個数
// 同じ値を何個も入れたいとき（multiset の代わり）:
//   ordered_set<pair<long long, long long>> ms;   // {値, 通し番号} を入れる
//   ms.insert({x, id++});
//   ms.order_of_key({x, -1});  // x 未満の要素の個数
// 計算量: O(log N)
// 注意: GCC 専用（AtCoder の C++23 (GCC) で使える）
// ============================================================
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

template <class T>
using ordered_set = __gnu_pbds::tree<T, __gnu_pbds::null_type, less<T>, __gnu_pbds::rb_tree_tag,
                                     __gnu_pbds::tree_order_statistics_node_update>;

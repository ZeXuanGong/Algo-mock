// 暴力解法：不用凸包，直接找分界线的方向。
// 两边离得最近的地方，要么是一个红点对一个蓝点，要么是一个点对一条边。所以最宽的分界带，
// 一定垂直于某个“红点到蓝点”的连线，或者平行于某两个同色点的连线。把这些方向全试一遍：
// 所有的点都投影到这个方向上，看红的和蓝的是不是完全错开。O((n+m)^3)，只能过小数据
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct P { ll x, y; };
vector<P> a, b;
bool apart(ll u, ll v) {                     // 投影到方向 (u, v)，两种颜色错开了没有
    ll a1 = LLONG_MAX, a2 = LLONG_MIN, b1 = LLONG_MAX, b2 = LLONG_MIN;
    for (P& p : a) { ll t = u * p.x + v * p.y; a1 = min(a1, t); a2 = max(a2, t); }
    for (P& p : b) { ll t = u * p.x + v * p.y; b1 = min(b1, t); b2 = max(b2, t); }
    return a2 < b1 || b2 < a1;
}
bool solve() {
    for (P& p : a) for (P& q : b) if (apart(q.x - p.x, q.y - p.y)) return true;
    for (P& p : a) for (P& q : a) if (apart(p.y - q.y, q.x - p.x)) return true;
    for (P& p : b) for (P& q : b) if (apart(p.y - q.y, q.x - p.x)) return true;
    return false;
}
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        a.resize(n); b.resize(m);
        for (P& p : a) cin >> p.x >> p.y;
        for (P& p : b) cin >> p.x >> p.y;
        cout << (solve() ? "Yes" : "No") << '\n';
    }
    return 0;
}

// 预期错误解法：只查“有没有一个角在对方里面”，没有查边和边。
// 红 (-2, 0)、(2, 0) 和蓝 (0, -2)、(0, 2) 交叉成十字，谁的角都不在对方里面，会输出 Yes，应该是 No。样例查不出来。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, int> pli;
const ll INF = 1e18;
const int N = 200005;

// ===== 册子 10.1（第 35 页），原样抄 =====
struct P { ll x, y; };            // 坐标是小数就改成 double
bool operator<(P a, P b) {        // 先比 x，再比 y
    return a.x < b.x || (a.x == b.x && a.y < b.y);
}
bool operator==(P a, P b) {
    return a.x == b.x && a.y == b.y;
}
ll cross(P a, P b, P c) {         // > 0：c 在 a→b 的左边
    return (b.x - a.x) * (c.y - a.y)
         - (b.y - a.y) * (c.x - a.x);
}
ll dot(P a, P b, P c) {           // 角 a：> 0 锐角，0 直角，< 0 钝角
    return (b.x - a.x) * (c.x - a.x)
         + (b.y - a.y) * (c.y - a.y);
}
ll dis2(P a, P b) { return dot(a, b, b); }      // 距离的平方
int sgn(ll v) { return (v > 0) - (v < 0); }
// ===== 板子到这里 =====
// ===== 册子 10.2（第 35 页），原样抄 =====
bool onSeg(P a, P b, P p) {       // p 在线段 ab 上，端点也算
    return cross(a, b, p) == 0 && dot(p, a, b) <= 0;
}
bool intersect(P a, P b, P c, P d) {      // ab 和 cd 有公共点
    int d1 = sgn(cross(c, d, a)), d2 = sgn(cross(c, d, b));
    int d3 = sgn(cross(a, b, c)), d4 = sgn(cross(a, b, d));
    if (d1 * d2 < 0 && d3 * d4 < 0) return true; // 互相横跨
    return onSeg(c, d, a) || onSeg(c, d, b)      // 碰到端点
        || onSeg(a, b, c) || onSeg(a, b, d);     // 不算就去掉
}
// ===== 板子到这里 =====
// ===== 册子 10.5（第 36 页），原样抄 =====
vector<P> hull(vector<P> p) {             // 返回顶点，逆时针
    sort(p.begin(), p.end());             // 先比 x，再比 y
    p.erase(unique(p.begin(), p.end()), p.end());
    int n = p.size(), k = 0;              // k：栈里有几个点
    if (n < 3) return p;
    vector<P> h(2 * n);
    for (int i = 0; i < n; i++) {         // 下半边，从左往右
        while (k >= 2 && cross(h[k-2], h[k-1], p[i]) <= 0)
            k--;
        h[k++] = p[i];
    }
    int t = k + 1;                        // 下半边不许再弹
    for (int i = n - 2; i >= 0; i--) {    // 上半边，从右往左
        while (k >= t && cross(h[k-2], h[k-1], p[i]) <= 0)
            k--;
        h[k++] = p[i];
    }
    h.resize(k - 1);                      // 最后又是起点，去掉
    return h;
}
// ===== 板子到这里 =====
// ===== 册子 10.7（第 37 页），原样抄 =====
int inside(const vector<P>& h, P q) {  // 1 里面，0 边上，-1 外面
    int c = 0, n = h.size();      // 凹的也行，O(n)
    for (int i = 0; i < n; i++) {
        P a = h[i], b = h[(i + 1) % n];
        if (onSeg(a, b, q)) return 0;
        if (a.y > b.y) swap(a, b);        // 向右的射线穿过几条边
        if (a.y <= q.y && q.y < b.y && cross(a, b, q) > 0)
            c ^= 1;
    }
    return c ? 1 : -1;
}
// ===== 板子到这里 =====

int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<P> a(n), b(m);
        for (P& p : a) cin >> p.x >> p.y;
        for (P& p : b) cin >> p.x >> p.y;
        a = hull(a); b = hull(b);
        n = a.size(); m = b.size();
        bool bad = false;                          // 错在这里：只看角在不在对方里面，没有看边和边
        for (int i = 0; i < n; i++) if (inside(b, a[i]) >= 0) bad = true;
        for (int j = 0; j < m; j++) if (inside(a, b[j]) >= 0) bad = true;
        cout << (bad ? "No" : "Yes") << '\n';
    }
    return 0;
}

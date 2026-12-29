#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
mt19937_64 rng;
ll rnd(ll l, ll r) { return l + (ll)(rng() % (unsigned long long)(r - l + 1)); }   // l 到 r 里随便一个整数

typedef pair<int, int> P;
struct G { vector<P> a, b; };
void out(const vector<G>& t) {
    cout << t.size() << '\n';
    for (auto& g : t) {
        cout << g.a.size() << ' ' << g.b.size() << '\n';
        for (auto& p : g.a) cout << p.first << ' ' << p.second << '\n';
        for (auto& p : g.b) cout << p.first << ' ' << p.second << '\n';
    }
}
vector<P> cloud(int n, int cx, int cy, int r) {          // (cx, cy) 周围一团，离中心横竖都不超过 r
    vector<P> a;
    while (n--) { int x = rnd(-r, r), y = rnd(-r, r); a.push_back(P(cx + x, cy + y)); }
    return a;
}
int gcd_(int a, int b) { return b ? gcd_(b, a % b) : a; }
vector<P> ring(int n, int dx, int dy, int s) {           // n 个角的凸多边形：方向都不同的小向量，按角度接起来
    vector<P> v, a;
    for (int x = -40; x <= 40; x++) for (int y = -40; y <= 40; y++)
        if (gcd_(abs(x), abs(y)) == 1) v.push_back(P(x, y));
    sort(v.begin(), v.end(), [](P p, P q) { return atan2(p.second, p.first) < atan2(q.second, q.first); });
    int x = 0, y = 0;
    for (int i = 0; i < n; i++) {
        P d = v[(size_t)i * v.size() / n];
        x += d.first; y += d.second;
        a.push_back(P(x * s + dx, y * s + dy));
    }
    return a;
}
vector<P> move_(vector<P> a, int dx, int dy) { for (P& p : a) { p.first += dx; p.second += dy; } return a; }
int width(const vector<P>& a) { int l = INT_MAX, r = INT_MIN; for (auto& p : a) { l = min(l, p.first); r = max(r, p.first); } return r - l; }
void small() {
    vector<G> t;
    for (int T = rnd(1, 20); T > 0; T--) {
        int ks[] = {2, 3, 6}, k = ks[rnd(0, 2)], n = rnd(1, 5), m = rnd(1, 5), s = rnd(0, 1) ? 0 : rnd(0, k);
        G g; g.a = cloud(n, -s, 0, k); g.b = cloud(m, s, 0, k);
        t.push_back(g);
    }
    out(t);
}
void data(int k) {
    const int M = 1000000;
    vector<G> t;
    if (k == 1) t = {{{P(0, 0), P(3, 0), P(0, 3)}, {P(2, 3), P(3, 2), P(4, 4)}}, {{P(0, 0), P(4, 0), P(4, 4), P(0, 4)}, {P(1, 2), P(2, 2)}}};
    if (k == 2) t = {{{P(-2, 0), P(2, 0)}, {P(0, -2), P(0, 2)}}, {{P(0, 0)}, {P(0, 0)}}, {{P(0, 0)}, {P(1, 0)}}};                       // 十字，单个点
    if (k == 3) t = {{{P(0, 0), P(2, 0)}, {P(1, 0)}}, {{P(0, 0), P(1, 0)}, {P(3, 0)}}, {{P(0, 0), P(4, 4)}, {P(2, 2), P(6, 6)}}, {{P(0, 0), P(1, 1), P(2, 2)}, {P(3, 3), P(9, 9)}}};   // 共线
    if (k == 4) t = {{{P(0, 0), P(2, 1), P(0, 2)}, {P(2, 0), P(2, 3), P(5, 1)}}, {{P(0, 0), P(4, 0), P(0, 4)}, {P(2, 2)}}, {{P(0, 0), P(4, 0), P(0, 4)}, {P(3, 2)}}, {{P(1, 1)}, {P(0, 0), P(4, 0), P(0, 4)}}};   // 正好碰到边
    if (k == 5) t = {{{P(-M, -M), P(M, M)}, {P(-M + 1, -M), P(M, M - 1)}}, {{P(-M, -M), P(M, -M), P(0, M)}, {P(0, M - 1)}}, {{P(-M, -M), P(M, -M), P(0, M)}, {P(1, M - 1)}},
                     {{P(266512, 360383), P(312230, 178201)}, {P(905930, 313422), P(155079, -89018)}}, {{P(-950744, -694580), P(764828, 390871)}, {P(769877, 270473), P(753600, 468582), P(675094, 217919)}}};   // 坐标很大
    if (k == 6) for (int i = 0; i < 20; i++) { G g; g.a = cloud(50, -(int)rnd(60, 110), 0, 100); g.b = cloud(50, rnd(60, 110), rnd(-60, 60), 100); t.push_back(g); }
    if (k == 7) for (int i = 0; i < 20; i++) {           // 两个 1000 边形挨在一起：隔 1，或者正好碰到
        G g; g.a = ring(1000, -500000 + 1000 * i, 7 * i, 1); g.b = move_(g.a, width(g.a) + (i % 2), 0);
        t.push_back(g);
    }
    if (k == 8) for (int i = 0; i < 20; i++) {           // 一个套着一个，或者套着一个点
        G g; g.a = ring(1000, 0, 0, 20); P c(0, 0); ll sx = 0, sy = 0;
        for (auto& p : g.a) { sx += p.first; sy += p.second; }
        c = P(sx / 1000, sy / 1000); g.b = i % 3 ? cloud(1000, c.first, c.second, 100 * (i + 1)) : vector<P>(1, c);
        if (i % 2) swap(g.a, g.b);
        t.push_back(g);
    }
    if (k == 9) for (int i = 0; i < 20; i++) { G g; int r = 400000; g.a = cloud(1000, -(int)rnd(380000, 420000), 0, r); g.b = cloud(1000, rnd(380000, 420000), rnd(-100000, 100000), r); t.push_back(g); }
    if (k == 10) for (int i = 0; i < 20; i++) {          // 1000 个点全在一条斜线上
        G g; int s = i % 4;
        for (int j = 0; j < 1000; j++) { g.a.push_back(P(j * 300, j * 200)); g.b.push_back(s == 0 ? P((j + 999) * 300, (j + 999) * 200) : s == 1 ? P((j + 1000) * 300, (j + 1000) * 200) : s == 2 ? P(j * 300, j * 200 + 1) : P(j * 300, 199800 - j * 200)); }
        t.push_back(g);
    }
    out(t);
}

// 用法：gen small 种子（对拍用的小数据）；gen data 第几组（data/ 里的数据，第 1 组是样例）
int main(int argc, char** argv) {
    string mode = argc > 1 ? argv[1] : "small";
    int k = argc > 2 ? atoi(argv[2]) : 1;
    rng.seed(mode == "small" ? k : 1000000 + k);
    if (mode == "small") small();
    else data(k);
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
mt19937_64 rng;
ll rnd(ll l, ll r) { return l + (ll)(rng() % (unsigned long long)(r - l + 1)); }   // l 到 r 里随便一个整数

typedef vector<pair<int, int> > V;                       // 一类零件：每款的价格和分数
struct G { int X; vector<V> a; };
void out(const vector<G>& t) {
    cout << t.size() << '\n';
    for (auto& g : t) {
        cout << g.a.size() << ' ' << g.X << '\n';
        for (auto& v : g.a) {
            cout << v.size();
            for (auto& x : v) cout << ' ' << x.first << ' ' << x.second;
            cout << '\n';
        }
    }
}
G rg(int n, int X, int kmin, int kmax, int pmax, int vmax) {
    G g; g.X = X;
    while (n--) {
        V v;
        for (int k = rnd(kmin, kmax); k > 0; k--) { int p = rnd(1, pmax); v.push_back({p, (int)rnd(0, vmax)}); }
        g.a.push_back(v);
    }
    return g;
}
int least(const G& g) {                                  // 买齐最少要几元
    int s = 0;
    for (auto& v : g.a) { int m = v[0].first; for (auto& x : v) m = min(m, x.first); s += m; }
    return s;
}
void small() {
    vector<G> t;
    for (int T = rnd(1, 5); T > 0; T--) { int n = rnd(1, 4), X = rnd(3, 16); t.push_back(rg(n, X, 1, 3, 8, 9)); }
    out(t);
}
void data(int k) {
    const int W = 1000000000, M = 10000;
    vector<G> t;
    if (k == 1) t = {{10, {{{3, 5}, {6, 10}}, {{4, 1}, {5, 8}}}}, {5, {{{3, 4}}, {{3, 9}}}}};
    if (k == 2) t = {{10, {{{4, 0}}, {{3, 7}, {9, 100}}, {{3, 1}}}}, {9, {{{4, 0}}, {{3, 7}, {9, 100}}, {{3, 1}}}}};     // 贵的那款分高，买了它就买不齐
    if (k == 3) t = {{3000, {{{1000, W}}, {{1000, W}}, {{1000, W}}}}};
    if (k == 4) t = {{1, {{{2, 5}}}}, {1, {{{1, 0}}}}, {2, {{{1, 0}}, {{1, 0}}}}};                                     // 0 分和买不齐是两回事
    if (k == 5) t = {{15, {{{2, 3}, {4, 6}, {5, 8}}, {{3, 4}, {6, 9}}, {{1, 1}, {4, 7}, {5, 8}}, {{2, 2}, {3, 4}}}}, {10, {{{1, 5}, {2, 6}}, {{3, 1}}}}};
    if (k == 6) for (int i = 0; i < 5; i++) t.push_back(rg(6, 100, 1, 6, 30, 100));
    if (k == 7) for (int i = 0; i < 5; i++) t.push_back(rg(100, M, 10, 10, 200, W));      // 最大，钱大致够
    if (k == 8) for (int i = 0; i < 5; i++) { G g = rg(100, M, 1, 10, 180, W); g.X = least(g) + (i < 2 ? 0 : i == 2 ? -1 : 50 * i); t.push_back(g); }   // 钱刚刚够，或者差 1 元
    if (k == 9) for (int i = 0; i < 5; i++) t.push_back(rg(100, M, 10, 10, M, W));        // 都很贵，买不齐
    if (k == 10) for (int i = 0; i < 5; i++) t.push_back(rg(100, M, 10, 10, 20, 1));      // 钱花不完，分数很多一样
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

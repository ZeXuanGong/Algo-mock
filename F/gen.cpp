#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
mt19937_64 rng;
ll rnd(ll l, ll r) { return l + (ll)(rng() % (unsigned long long)(r - l + 1)); }   // l 到 r 里随便一个整数

struct E { int u, v, w; };
struct G { int n; vector<E> e; };
void out(const vector<G>& a) {
    cout << a.size() << '\n';
    for (auto& g : a) {
        cout << g.n << ' ' << g.e.size() << '\n';
        for (auto& x : g.e) cout << x.u << ' ' << x.v << ' ' << x.w << '\n';
    }
}
void more(G& g, int m, int k) {                          // 再加 m 条随机的路，长度 1 到 k
    while (m--) {
        int u = rnd(1, g.n), v = rnd(1, g.n - 1);
        if (v >= u) v++;
        g.e.push_back({u, v, (int)rnd(1, k)});
    }
}
G chain(int n, int times, int w) {                       // 一条链，相邻两点之间有 times 条一样长的路
    G g; g.n = n;
    for (int i = 1; i < n; i++) for (int j = 0; j < times; j++) g.e.push_back(j % 2 ? E{i + 1, i, w} : E{i, i + 1, w});
    return g;
}
void small() {
    vector<G> a;
    for (int T = rnd(1, 5); T > 0; T--) {
        G g; g.n = rnd(2, 6);
        more(g, rnd(0, 11), rnd(1, 3));
        a.push_back(g);
    }
    out(a);
}
void data(int k) {
    const int N = 100000, W = 1000000000;
    vector<G> a;
    if (k == 1) a = {{4, {{1, 2, 1}, {2, 4, 2}, {1, 3, 2}, {3, 4, 1}, {2, 3, 1}}}, {3, {{1, 2, 5}}}};
    if (k == 2) a = {{2, {{1, 2, 4}, {2, 1, 4}, {1, 2, 5}}}, {2, {{2, 1, 3}}}};
    if (k == 3) a = {{4, {{1, 3, 10}, {1, 2, 2}, {2, 3, 3}, {3, 4, 1}, {1, 4, 9}}}, {3, {{1, 3, 9}, {1, 3, 9}, {1, 2, 4}, {2, 3, 4}}}};   // 先走到的不是最短的
    if (k == 4) a = {chain(36, 2, W)};                                           // 2^35 条，每条 350 亿秒
    if (k == 5) a = {{3, {{1, 2, 1}, {2, 3, 1}}}, {3, {{1, 2, 1}}}, {3, {{1, 2, 3}, {2, 3, 4}}}, {2, {}}, {4, {{2, 3, 1}, {3, 4, 1}}}};   // 查清空
    if (k == 6) for (int i = 0; i < 5; i++) { G g; g.n = 1000; more(g, 5000, 3); a.push_back(g); }
    if (k == 7) {                                        // 一串菱形，每过一个，条数乘 2
        for (int t = 0; t < 2; t++) {
            G g; g.n = 3 * 33333 + 1;
            for (int i = 1; i < g.n; i += 3) { g.e.push_back({i, i + 1, W}); g.e.push_back({i, i + 2, W}); g.e.push_back({i + 1, i + 3, W}); g.e.push_back({i + 2, i + 3, W}); }
            a.push_back(g);
        }
    }
    if (k == 8) {                                        // 网格图，每步 1 秒，条数是组合数
        G g; g.n = 300 * 333;
        for (int i = 0; i < 300; i++) for (int j = 0; j < 333; j++) {
            int x = i * 333 + j + 1;
            if (j < 332) g.e.push_back({x, x + 1, 1});
            if (i < 299) g.e.push_back({x, x + 333, 1});
        }
        a.push_back(g);
    }
    if (k == 9) for (int t = 0; t < 2; t++) { G g = chain(N, 1, 1); more(g, 100001, 9); a.push_back(g); }
    if (k == 10) { G g; g.n = N; for (int i = 2; i < N; i++) { g.e.push_back({1, i, (int)rnd(1, 5)}); g.e.push_back({i, N, (int)rnd(1, 5)}); } a.push_back(g); }   // 1 和 n 的边特别多
    out(a);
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

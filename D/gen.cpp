#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
mt19937_64 rng;
ll rnd(ll l, ll r) { return l + (ll)(rng() % (unsigned long long)(r - l + 1)); }   // l 到 r 里随便一个整数

struct E { int u, v, w; };
void out(const vector<int>& c, const vector<E>& e) {
    cout << c.size() << ' ' << e.size() << '\n';
    for (size_t i = 0; i < c.size(); i++) cout << c[i] << (i + 1 < c.size() ? ' ' : '\n');
    for (auto& x : e) cout << x.u << ' ' << x.v << ' ' << x.w << '\n';
}
void rnds(int n, int m, int kc, int kw, vector<int>& c, vector<E>& e) {      // 随机：热水机最贵 kc，管道最贵 kw
    for (int i = 0; i < n; i++) c.push_back(rnd(1, kc));
    while (m-- && n > 1) {
        int u = rnd(1, n), v = rnd(1, n - 1);
        if (v >= u) v++;
        e.push_back({u, v, (int)rnd(1, kw)});
    }
}
void small() {
    vector<int> c; vector<E> e;
    int k = rnd(0, 1) ? 5 : 20;
    rnds(rnd(1, 5), rnd(0, 7), k, k, c, e);
    out(c, e);
}
void data(int k) {
    const int N = 100000, M = 200000, W = 1000000000;
    vector<int> c; vector<E> e;
    if (k == 1) { c = {10, 3, 8, 9, 4}; e = {{1, 2, 6}, {2, 3, 2}, {1, 3, 5}, {3, 4, 7}, {4, 5, 5}}; }
    if (k == 2) c = {W, W, W};
    if (k == 3) { c = {5, 9, 8, 7, 2, 6}; e = {{1, 2, 3}, {2, 3, 4}, {5, 6, 1}, {5, 6, 2}}; }
    if (k == 4) { c = {1, 1, 1, 1}; e = {{1, 2, 5}, {2, 3, 5}, {3, 4, 5}, {4, 1, 5}}; }
    if (k == 5) c = {7};
    if (k == 6) rnds(1000, 3000, 1000, 1000, c, e);
    if (k == 7) rnds(N, M, W, W, c, e);
    if (k == 8) {                                        // 一条长链，只有中间一台便宜
        c.assign(N, W); c[N / 2] = 1;
        for (int i = 1; i < N; i++) e.push_back({i, i + 1, W - i});
        for (int i = 1; i < N; i++) e.push_back({i + 1, i, W});
    }
    if (k == 9) rnds(N, M, 100, 10, c, e);               // 管道便宜，很多一样的价钱
    if (k == 10) c.assign(N, W);                         // 没有管道，总价 10^14
    out(c, e);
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

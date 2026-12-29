#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
mt19937_64 rng;
ll rnd(ll l, ll r) { return l + (ll)(rng() % (unsigned long long)(r - l + 1)); }   // l 到 r 里随便一个整数

struct G { int M; vector<int> w; };
void out(const vector<G>& a) {
    cout << a.size() << '\n';
    for (auto& g : a) {
        cout << g.w.size() << ' ' << g.M << '\n';
        for (size_t i = 0; i < g.w.size(); i++) cout << g.w[i] << (i + 1 < g.w.size() ? ' ' : '\n');
    }
}
G rg(int n, int M, int k) {                              // n 个人，每人宽 1 到 k
    G g; g.M = M;
    while (n--) g.w.push_back(rnd(1, min(M, k)));
    return g;
}
void small() {
    vector<G> a;
    for (int T = rnd(1, 5); T > 0; T--) a.push_back(rg(rnd(1, 9), rnd(3, 12), rnd(0, 1) ? 3 : 12));
    out(a);
}
void data(int k) {
    const int N = 2000, M = 100000;
    vector<G> a;
    if (k == 1) a = {{10, {1, 6, 1, 7, 4}}, {10, {2, 1, 1}}};
    if (k == 2) a = {{M, {1, M, 1}}, {M, {1, M, 1, 1, M}}};                      // r * r 超过 int
    if (k == 3) a = {{5, {3}}, {10, {1, 1, 1, 1}}, {5, {5, 5}}, {1, {1, 1, 1}}, {9, {4, 4, 9}}};
    if (k == 4) a = {{6, {3, 2, 2, 5}}, {12, {3, 4, 2, 5, 6, 1, 7, 2, 12, 1, 1, 3}}};
    if (k == 5) for (int i = 0; i < 5; i++) a.push_back(rg(15, 20, 9));
    if (k == 6) for (int i = 0; i < 5; i++) a.push_back(rg(300, 100, 40));
    if (k == 7) for (int i = 0; i < 5; i++) a.push_back(rg(N, M, 1));            // 站得下几万人，里层循环最长
    if (k == 8) for (int i = 0; i < 5; i++) a.push_back(rg(N, M, 60));
    if (k == 9) for (int i = 0; i < 5; i++) a.push_back(rg(N, M, M / (i + 1)));
    if (k == 10) { for (int i = 0; i < 4; i++) a.push_back(rg(N, M, 1000)); a.push_back(rg(N, 1, 1)); }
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

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
mt19937_64 rng;
ll rnd(ll l, ll r) { return l + (ll)(rng() % (unsigned long long)(r - l + 1)); }   // l 到 r 里随便一个整数

struct G { vector<int> a, b; vector<vector<int> > x, y; };
void line(const vector<int>& v, bool head) {
    if (head) cout << v.size() << ' ';
    for (size_t i = 0; i < v.size(); i++) cout << v[i] << (i + 1 < v.size() ? ' ' : '\n');
}
void out(const vector<G>& t) {
    cout << t.size() << '\n';
    for (auto& g : t) {
        cout << g.x.size() << ' ' << g.a.size() << ' ' << g.b.size() << '\n';
        line(g.a, false); line(g.b, false);
        for (size_t i = 0; i < g.x.size(); i++) { line(g.x[i], true); line(g.y[i], true); }
    }
}
vector<int> pick(int n, int k) {                         // 从 1..n 里挑 k 个不同的，从小到大
    vector<int> p(n);
    for (int i = 0; i < n; i++) { p[i] = i + 1; swap(p[i], p[rnd(0, i)]); }
    p.resize(k);
    sort(p.begin(), p.end());
    return p;
}
G rg(int n, int A, int B, int cap, int lo, int hi) {     // 上限 1 到 cap；每场合适的场地、裁判各 lo 到 hi 个
    G g;
    while (A--) g.a.push_back(rnd(1, cap));
    while (B--) g.b.push_back(rnd(1, cap));
    A = g.a.size(); B = g.b.size();
    while (n--) { g.x.push_back(pick(A, rnd(min(lo, A), min(hi, A)))); g.y.push_back(pick(B, rnd(min(lo, B), min(hi, B)))); }
    return g;
}
void small() {
    vector<G> t;
    for (int T = rnd(1, 5); T > 0; T--) { int n = rnd(1, 4), A = rnd(1, 3), B = rnd(1, 3); t.push_back(rg(n, A, B, 2, 1, 3)); }
    out(t);
}
void data(int k) {
    if (k == 1) { cout << "2\n4 2 3\n1 2\n2 1 2\n1 2\n2 2 3\n2 1 2\n1 2\n1 2\n1 2\n1 2\n1 3\n3 1 1\n3\n2\n1 1\n1 1\n1 1\n1 1\n1 1\n1 1\n"; return; }
    if (k == 2) { cout << "2\n1 2 2\n1 1\n1 1\n2 1 2\n2 1 2\n2 3 3\n1 1 1\n1 1 1\n3 1 2 3\n3 1 2 3\n1 1\n1 1\n"; return; }      // 一场比赛只能算一次
    if (k == 3) { cout << "2\n4 1 2\n3\n1 1\n1 1\n2 1 2\n1 1\n2 1 2\n1 1\n1 1\n1 1\n1 2\n3 3 1\n100 100 100\n2\n3 1 2 3\n1 1\n3 1 2 3\n1 1\n3 1 2 3\n1 1\n"; return; }
    vector<G> t;
    if (k == 4) for (int i = 0; i < 5; i++) t.push_back(rg(6, 4, 3, 2, 1, 2));
    if (k == 5) for (int i = 0; i < 5; i++) t.push_back(rg(50, 12, 9, 6, 1, 3));
    if (k == 6) for (int i = 0; i < 5; i++) t.push_back(rg(300, 100, 100, 4, 100, 100));   // 名单都是满的，边最多
    if (k == 7) for (int i = 0; i < 5; i++) t.push_back(rg(300, 100, 100, 5, 1, 3));       // 名单很短，先来先得差得最多
    if (k == 8) for (int i = 0; i < 5; i++) t.push_back(rg(300, 100, 100, 100, 30, 60));
    if (k == 9) for (int i = 0; i < 5; i++) t.push_back(rg(300, i % 2 ? 1 : 100, i % 2 ? 100 : 1, 100, 1, 100));
    if (k == 10) for (int i = 0; i < 5; i++) t.push_back(rg(300, 40 + 10 * i, 80 - 10 * i, 6, 1, 2));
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

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
mt19937_64 rng;
ll rnd(ll l, ll r) { return l + (ll)(rng() % (unsigned long long)(r - l + 1)); }   // l 到 r 里随便一个整数

void out(int m, int k, const vector<int>& a) {
    cout << a.size() << ' ' << m << ' ' << k << '\n';
    for (size_t i = 0; i < a.size(); i++) cout << a[i] << (i + 1 < a.size() ? ' ' : '\n');
}
vector<int> rv(int n, int hi) {
    vector<int> a;
    while (n--) a.push_back(rnd(1, hi));
    return a;
}
void small() {
    int h[] = {3, 20, 100}, n = rnd(1, 5), m = rnd(1, 9), k = rnd(1, 3);
    out(m, k, rv(n, h[rnd(0, 2)]));
}
void data(int k) {
    const int N = 100000, M = 300000, W = 1000000000;
    if (k == 1) out(4, 2, {100, 9, 30});
    if (k == 2) out(100, 3, {8, 5});                     // 券用不完，队列会空
    if (k == 3) out(1, 1, {W, W, W, W});                 // 总价超过 int
    if (k == 4) out(1, 1, {1});
    if (k == 5) out(7, 2, {40, 40, 3, 17, 25, 41});
    if (k == 6) out(3000, 4, rv(1000, 1000));
    if (k == 7) out(M, 3, rv(N, W));                     // 券正好够每件 3 张
    if (k == 8) out(M, 30, vector<int>(N, W));
    if (k == 9) out(M, 30, rv(10, W));                   // 东西很少，券特别多
    if (k == 10) out(M, 2, rv(N, 1000));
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

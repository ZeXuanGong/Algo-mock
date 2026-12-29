#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
mt19937_64 rng;
ll rnd(ll l, ll r) { return l + (ll)(rng() % (unsigned long long)(r - l + 1)); }   // l 到 r 里随便一个整数

string rs(int n, const string& abc) {
    string s;
    for (int i = 0; i < n; i++) s += abc[rnd(0, abc.size() - 1)];
    return s;
}
void small() {
    string abc[] = {"RB", "RB", "RRB", "RBB", "R"};
    int n = rnd(2, 14);
    cout << n << '\n' << rs(n, abc[rnd(0, 4)]) << '\n';
}
void data(int k) {
    const int N = 200000, H = N / 2;
    string s;
    if (k == 1) s = "RRRBBRBB";
    if (k == 2) s = "RRBRBB";                            // 几个 k 一样多
    if (k == 3) s = "RRRRR";                             // 一对都没有
    if (k == 4) s = "BR";
    if (k == 5) s = "BBBBRRRRRBRBBR";                    // 左蓝右红的特别多
    if (k == 6) s = rs(1000, "RB");
    if (k == 7) s = string(H, 'R') + string(H, 'B');     // 对数最大，10^5
    if (k == 8) s = rs(N, "RB");
    if (k == 9) for (int i = 0; i < H; i++) s += "RB";   // 每个奇数的 k 都很多
    if (k == 10) s = string(H, 'B') + string(H, 'R');
    cout << s.size() << '\n' << s << '\n';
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

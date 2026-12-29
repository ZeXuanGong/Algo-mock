#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
mt19937_64 rng;
ll rnd(ll l, ll r) { return l + (ll)(rng() % (unsigned long long)(r - l + 1)); }   // l 到 r 里随便一个整数

typedef pair<string, string> pss;
string rs(int n, const string& abc) {                    // 长度 n，字符从 abc 里随便挑
    string s;
    for (int i = 0; i < n; i++) s += abc[rnd(0, abc.size() - 1)];
    return s;
}
string rep(const string& x, int n) {                     // 把 x 一直重复到长度 n
    string s;
    while ((int)s.size() < n) s += x;
    return s.substr(0, n);
}
pss plant(int n, int m, int k, const string& abc) {      // 让 s 的最后 k 个和 t 的前 k 个一样
    string s = rs(n, abc), t = rs(m, abc);
    for (int i = 0; i < k; i++) t[i] = s[n - k + i];
    return pss(s, t);
}
void out(const vector<pss>& a) {
    cout << a.size() << '\n';
    for (auto& x : a) cout << x.first << '\n' << x.second << '\n';
}
void small() {
    vector<pss> a;
    string abc[] = {"a", "ab", "ab", "abc"};
    for (int T = rnd(1, 5); T > 0; T--) {
        string c = abc[rnd(0, 3)];
        a.push_back(pss(rs(rnd(1, 8), c), rs(rnd(1, 8), c)));
    }
    out(a);
}
void data(int k) {
    const int M = 500000;
    string az = "abcdefghijklmnopqrstuvwxyz";
    vector<pss> a;
    if (k == 1) a = {pss("abcde", "cdefg"), pss("aaa", "aa"), pss("abcab", "abc")};
    if (k == 2) a = {pss("ab", "abab"), pss("b", "abab"), pss("a", "a"), pss("a", "b"), pss("abab", "ab")};
    if (k == 3) a = {pss("aabaaab", "aabaaabaa"), pss("abaabaa", "baabaab"), pss("abababb", "bbabababb"), pss("xabcabc", "abcabcabc"), pss("aaaaab", "aaaab")};
    if (k == 4) for (int i = 0; i < 5; i++) { int n = rnd(1, 20), m = rnd(1, 20); a.push_back(plant(n, m, rnd(0, min(n, m)), "ab")); }
    if (k == 5) for (int i = 0; i < 5; i++) { int n = rnd(500, 1000), m = rnd(500, 1000); a.push_back(plant(n, m, rnd(0, 500), az)); }
    if (k == 6) for (int i = 0; i < 5; i++) a.push_back(plant(M, M, rnd(1, M), "ab"));
    if (k == 7) {                                        // 几乎全是 a，一个一个试会超时
        string x(M, 'a'), y = x, z = x;
        y[M - 1] = 'b'; z[0] = 'b';
        a = {pss(x, y), pss(z, x), pss(x, x), pss(z, y), pss(y, x)};
    }
    if (k == 8) a = {pss(rep("ab", M), rep("ba", M)), pss(rep("aab", M), rep("aba", M)), pss(rep("abcab", M), rep("cab", M)), pss("aaa", string(M, 'a')), pss(string(M, 'a'), "aab")};
    if (k == 9) {                                        // 斐波那契串：退回去的次数最多
        string x = "a", y = "ab";
        while ((int)y.size() < M) { string z = y + x; x = y; y = z; }
        y = y.substr(0, M);
        a = {pss(y, y), pss(y, y.substr(1)), pss(y.substr(7), y), pss(y.substr(0, 300001), y), pss(y, y.substr(0, 200003))};
    }
    if (k == 10) for (int i = 0; i < 5; i++) a.push_back(plant(rnd(1, 60000), 60000, 0, az)), a.back().second = a.back().first + a.back().second;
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

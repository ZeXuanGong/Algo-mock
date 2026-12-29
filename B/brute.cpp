// 暴力解法：第 1～3 题真的把数算出来，再看每个选项对不对。
// 第 4、5 题是结论，算不出来，依据写在 editorial.md 里，这里直接写答案。
#include <bits/stdc++.h>
using namespace std;
typedef long double ld;

// 两个 n 下的比值变化不到一成，就当它是常数，也就是“一样大”
bool same(ld r1, ld r2) { return fabsl(r2 / r1 - 1) < 0.1L; }
string pick(const vector<bool>& ok) {
    string s;
    for (int i = 0; i < 5; i++) if (ok[i]) s += char('A' + i);
    return s;
}

// ---------- 第 1 题：n = 2^500 和 2^1000 时，f(n) / (n lg n) 变了多少 ----------
vector<bool> q1() {
    vector<bool> ok;
    for (int id = 0; id < 5; id++) {
        ld r[2];
        for (int t = 0; t < 2; t++) {
            ld k = t ? 1000 : 500;                         // n = 2^k，lg n = k
            if (id == 0) r[t] = 2 * k / k;                 // n lg(n^2)
            if (id == 1) r[t] = k * k / k;                 // n lg^2 n
            if (id == 2) r[t] = lgammal(powl(2, k) + 1) / logl(2) / powl(2, k) / k;    // lg(n!)
            if (id == 3) r[t] = powl(2, 0.01L * k) / k;    // n^1.01
            if (id == 4) r[t] = (k * logl(2) + 0.5772156649L) / k;                     // n(1 + 1/2 + ... + 1/n)
        }
        ok.push_back(same(r[0], r[1]));
    }
    return ok;
}

// ---------- 第 2 题：照着递归式把 T(n) 算出来，再除以选项里写的答案 ----------
ld quot(int id, int k) {
    ld T = 1;
    if (id == 0) { for (int i = 1; i <= k; i++) T = 2 * T + powl(2, i); return T / powl(2, k); }             // n = 4^k，√n = 2^k
    if (id == 1) { for (int i = 1; i <= k; i++) T = 9 * T + powl(3, i); return T / powl(9, k); }             // n = 3^k
    if (id == 2) { T = 0; ld n = powl(2, k); for (ld x = n; x >= 1; x *= 0.9L) T += x; return T / (n * k); } // n = 2^k
    if (id == 3) { for (int i = 1; i <= k; i++) T = 2 * T + powl(4, i); return T / powl(4, k); }             // n = 2^k
    T = 0;                                                                                                   // n = 10000 k
    int n = 10000 * k;
    for (int i = 1; i <= n; i++) T += log2l(i);
    return T / (n * log2l(n));
}
vector<bool> q2() {
    vector<bool> ok;
    for (int id = 0; id < 5; id++) ok.push_back(same(quot(id, 100), quot(id, 200)));
    return ok;
}

// ---------- 第 3 题：按定义算前缀函数，一个长度一个长度地试 ----------
vector<bool> q3() {
    string P = "aabaaab", S = "aabaabaaab";
    vector<int> pi(P.size() + 1, 0);
    for (int q = 1; q <= (int)P.size(); q++)
        for (int k = 1; k < q; k++)
            if (P.substr(0, k) == P.substr(q - k, k)) pi[q] = k;
    return {pi[4] == 1, pi[7] == 3, pi[6] == 3, pi[6] == 0, S.substr(3, P.size()) == P};
}

int main() {
    cout << pick(q1()) << '\n' << pick(q2()) << '\n' << pick(q3()) << '\n';
    cout << "BC\nBCD\n";
    return 0;
}

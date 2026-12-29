// 预期错误解法：照抄“分组背包”，每一类最多买一件，可以不买。
// 题目要求每一类正好一件。样例第二组会输出 9，应该是 -1。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        int n, X;
        cin >> n >> X;
        vector<ll> f(X + 1, 0);
        while (n--) {
            int k;
            cin >> k;
            vector<pair<int, ll> > a(k);
            for (auto& x : a) cin >> x.first >> x.second;
            for (int c = X; c >= 0; c--)
                for (auto& x : a)
                    if (c >= x.first) f[c] = max(f[c], f[c - x.first] + x.second);   // f[c] 原来的值留了下来，就是“这一类不买”
        }
        cout << f[X] << '\n';
    }
    return 0;
}

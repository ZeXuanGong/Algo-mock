// 暴力解法：每一类买哪一款，全部试一遍。最多 10^n 种，只能过 n ≤ 6 左右
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n;
vector<pair<int, ll> > a[105];
ll go(int i, int money) {                    // 第 i 类往后，还剩 money 元，最高多少分；买不齐是 -1
    if (i > n) return 0;
    ll best = -1;
    for (auto& x : a[i]) {
        if (x.first > money) continue;
        ll r = go(i + 1, money - x.first);
        if (r >= 0) best = max(best, r + x.second);
    }
    return best;
}
int main() {
    int T;
    cin >> T;
    while (T--) {
        int X;
        cin >> n >> X;
        for (int i = 1; i <= n; i++) {
            int k;
            cin >> k;
            a[i].resize(k);
            for (auto& x : a[i]) cin >> x.first >> x.second;
        }
        cout << go(1, X) << '\n';
    }
    return 0;
}

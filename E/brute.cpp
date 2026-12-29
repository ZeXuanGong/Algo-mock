// 暴力解法：每两个人之间断不断开，全部试一遍。O(2^(n-1) · n)，只能过 n ≤ 20
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n; ll M;
        cin >> n >> M;
        vector<ll> w(n);
        for (ll& x : w) cin >> x;
        ll best = LLONG_MAX;
        for (int s = 0; s < (1 << (n - 1)); s++) {    // 第 i 位是 1：第 i 个人后面断开（从 0 数）
            ll sum = 0, len = w[0];
            bool ok = true;
            for (int i = 1; i < n && ok; i++) {
                if (s >> (i - 1) & 1) { sum += (M - len) * (M - len); len = w[i]; }
                else len += 1 + w[i];
                if (len > M) ok = false;
            }
            if (ok) best = min(best, sum);
        }
        cout << best << '\n';
    }
    return 0;
}

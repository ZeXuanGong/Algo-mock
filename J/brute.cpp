// 暴力解法：每件东西用几张券（0 到 k 张），全部试一遍。O((k+1)^n)，只能过很小的数据
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n, m, k, a[100005];
ll go(int i, int left) {                     // 第 i 件往后，还剩 left 张券，最少付多少
    if (i == n) return 0;
    ll best = LLONG_MAX;
    int x = a[i];
    for (int c = 0; c <= k && c <= left; c++) {
        best = min(best, x + go(i + 1, left - c));
        x /= 2;
    }
    return best;
}
int main() {
    cin >> n >> m >> k;
    for (int i = 0; i < n; i++) cin >> a[i];
    cout << go(0, m) << '\n';
    return 0;
}

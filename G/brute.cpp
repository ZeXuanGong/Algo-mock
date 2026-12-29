// 暴力解法：一场一场地决定：不办，或者挑一块场地、一名裁判。全部试一遍，只能过 n ≤ 6 左右
#include <bits/stdc++.h>
using namespace std;
int n, A, B, a[105], b[105];
vector<int> x[305], y[305];
int go(int i) {                              // 第 i 场往后，最多还能办几场
    if (i > n) return 0;
    int best = go(i + 1);
    for (int u : x[i]) for (int v : y[i])
        if (a[u] > 0 && b[v] > 0) {
            a[u]--; b[v]--;
            best = max(best, 1 + go(i + 1));
            a[u]++; b[v]++;
        }
    return best;
}
int main() {
    int T;
    cin >> T;
    while (T--) {
        cin >> n >> A >> B;
        for (int j = 1; j <= A; j++) cin >> a[j];
        for (int j = 1; j <= B; j++) cin >> b[j];
        for (int i = 1; i <= n; i++) {
            int k;
            cin >> k; x[i].resize(k); for (int& u : x[i]) cin >> u;
            cin >> k; y[i].resize(k); for (int& v : y[i]) cin >> v;
        }
        cout << go(1) << '\n';
    }
    return 0;
}

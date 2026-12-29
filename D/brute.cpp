// 暴力解法：每栋楼装不装、每条管道铺不铺，全部试一遍。O(2^(n+m) · (n+m))，只能过 n + m ≤ 20
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n, m, c[30], u[30], v[30], w[30], fa[30];
int find(int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); }
int main() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> c[i];
    for (int i = 0; i < m; i++) cin >> u[i] >> v[i] >> w[i];
    ll best = LLONG_MAX;
    for (int a = 0; a < (1 << n); a++)            // a 的第 i 位：第 i + 1 栋装不装
        for (int b = 0; b < (1 << m); b++) {      // b 的第 i 位：第 i 条管道铺不铺
            ll sum = 0;
            for (int i = 1; i <= n; i++) fa[i] = i;
            for (int i = 0; i < m; i++)
                if (b >> i & 1) { sum += w[i]; fa[find(u[i])] = find(v[i]); }
            vector<bool> hot(n + 1, false);       // 这一片里有没有热水机
            for (int i = 1; i <= n; i++)
                if (a >> (i - 1) & 1) { sum += c[i]; hot[find(i)] = true; }
            bool ok = true;
            for (int i = 1; i <= n; i++) if (!hot[find(i)]) ok = false;
            if (ok) best = min(best, sum);
        }
    cout << best << '\n';
    return 0;
}

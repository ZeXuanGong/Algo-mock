// 暴力解法：深搜，把每条不重复走点的路线都走一遍，记下最短的有几条。只能过很小的图
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n, m;
vector<pair<int, ll> > g[100005];
bool seen[100005];
ll best, cnt;
void go(int u, ll len) {
    if (u == n) {
        if (len < best) { best = len; cnt = 0; }
        if (len == best) cnt++;
        return;
    }
    seen[u] = true;
    for (auto& e : g[u]) if (!seen[e.first]) go(e.first, len + e.second);
    seen[u] = false;
}
int main() {
    int T;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        for (int i = 1; i <= n; i++) g[i].clear();
        while (m--) {
            int u, v; ll w;
            cin >> u >> v >> w;
            g[u].push_back({v, w});
            g[v].push_back({u, w});
        }
        best = LLONG_MAX; cnt = 0;
        go(1, 0);
        if (cnt == 0) cout << -1 << '\n';
        else cout << best << ' ' << cnt % 1000000007 << '\n';
    }
    return 0;
}

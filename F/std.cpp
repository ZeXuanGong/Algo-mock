#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, int> pli;
const ll INF = 1e18;
const int N = 200005;

const ll MOD = 1e9 + 7;
ll cnt[N];                                // cnt[v]：到 v 的最快路线有几条
// ===== 册子 8.6（第 29 页），改了几行 =====
vector<pair<int, ll> > g[N];              // (到哪, 边权)，边权 >= 0
ll d[N]; int pre[N];
void dijkstra(int s, int n) {
    for (int i = 1; i <= n; i++) { d[i] = INF; pre[i] = 0; }
    priority_queue<pli, vector<pli>, greater<pli> > q;
    d[s] = 0; cnt[s] = 1; q.push(pli(0, s)); // ← 改了这里
    while (!q.empty()) {
        ll c = q.top().first;
        int u = q.top().second; q.pop();
        if (c > d[u]) continue;           // 旧记录，跳过
        for (auto& e : g[u]) {
            int v = e.first; ll w = e.second;
            if (c + w > d[v]) continue;   // ← 改了这里
            if (c + w == d[v]) { cnt[v] = (cnt[v] + cnt[u]) % MOD; continue; } // ← 改了这里
            cnt[v] = cnt[u];              // ← 改了这里
            d[v] = c + w; pre[v] = u;     // 松弛
            q.push(pli(d[v], v));
        }
    }
}
// ===== 板子到这里 =====

int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        for (int i = 1; i <= n; i++) g[i].clear();
        while (m--) {
            int u, v; ll w;
            cin >> u >> v >> w;
            g[u].push_back({v, w});
            g[v].push_back({u, w});
        }
        dijkstra(1, n);
        if (d[n] == INF) cout << -1 << '\n';
        else cout << d[n] << ' ' << cnt[n] << '\n';
    }
    return 0;
}

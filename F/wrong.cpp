// 预期错误解法：走到更短的路线时，忘了把以前数的作废，还在往上加。
// 先走到一条 10 秒的，后来才走到一条 5 秒的，会数成 2 条，应该是 1 条。样例查不出来。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll, int> pli;
const ll INF = 1e18, MOD = 1e9 + 7;
vector<pair<int, ll> > g[100005];
ll d[100005], cnt[100005];
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        for (int i = 1; i <= n; i++) { g[i].clear(); d[i] = INF; cnt[i] = 0; }
        while (m--) {
            int u, v; ll w;
            cin >> u >> v >> w;
            g[u].push_back({v, w});
            g[v].push_back({u, w});
        }
        priority_queue<pli, vector<pli>, greater<pli> > q;
        d[1] = 0; cnt[1] = 1; q.push(pli(0, 1));
        while (!q.empty()) {
            ll c = q.top().first; int u = q.top().second; q.pop();
            if (c > d[u]) continue;
            for (auto& e : g[u]) {
                int v = e.first; ll x = c + e.second;
                if (x > d[v]) continue;
                cnt[v] = (cnt[v] + cnt[u]) % MOD;      // 错在这里：x < d[v] 时应该是 cnt[v] = cnt[u]
                if (x < d[v]) { d[v] = x; q.push(pli(x, v)); }
            }
        }
        if (d[n] == INF) cout << -1 << '\n';
        else cout << d[n] << ' ' << cnt[n] << '\n';
    }
    return 0;
}

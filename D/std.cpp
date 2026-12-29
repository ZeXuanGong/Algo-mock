#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, int> pli;
const ll INF = 1e18;
const int N = 200005;

// ===== 册子 8.4（第 28 页），原样抄 =====
int fa[N], sz[N];
void init(int n) {
    for (int i = 1; i <= n; i++) { fa[i] = i; sz[i] = 1; }
}
int find(int x) {
    while (fa[x] != x) x = fa[x] = fa[fa[x]];
    return x;
}
bool unite(int x, int y) {                // 本来就连着返回 false
    x = find(x); y = find(y);
    if (x == y) return false;
    if (sz[x] > sz[y]) swap(x, y);
    fa[x] = y; sz[y] += sz[x];
    return true;
}
// ===== 板子到这里 =====
// ===== 册子 8.10（第 31 页），原样抄 =====
struct Edge { int u, v; ll w; };
bool byW(const Edge& a, const Edge& b) { return a.w < b.w; }
ll kruskal(int n, vector<Edge> es) {      // 要用并查集
    sort(es.begin(), es.end(), byW);
    init(n);
    ll sum = 0; int cnt = 0;
    for (Edge& e : es)
        if (unite(e.u, e.v)) { sum += e.w; cnt++; }
    return cnt == n - 1 ? sum : -1;       // -1：不连通
}
// ===== 板子到这里 =====

int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n, m;
    cin >> n >> m;
    vector<Edge> es;
    for (int i = 1; i <= n; i++) {
        ll c;
        cin >> c;
        es.push_back({n + 1, i, c});               // 装热水机 = 接到一个想象的“总站” n + 1
    }
    while (m--) {
        int u, v; ll w;
        cin >> u >> v >> w;
        es.push_back({u, v, w});
    }
    cout << kruskal(n + 1, es) << '\n';            // 点多了一个
    return 0;
}

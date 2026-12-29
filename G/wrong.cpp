// 预期错误解法：一场比赛没有拆成两个点。
// 只有一场比赛、两块场地、两名裁判都合适时，可以流过去 2 份，会输出 2，应该是 1。样例查不出来。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, int> pli;
const ll INF = 1e18;
const int N = 200005;

// ===== 册子 9.1（第 32 页），原样抄 =====
struct Dinic {
    struct E { int to; ll c; };           // c：还能送多少
    int n;
    vector<E> e;                          // 第 i 条和 i^1 是一对
    vector<vector<int> > g;
    vector<int> lv, cur;
    Dinic(int n) : n(n), g(n + 1) {}      // 点 0..n
    void add(int u, int v, ll c, ll back = 0) {
        g[u].push_back(e.size()); e.push_back({v, c});
        g[v].push_back(e.size()); e.push_back({u, back});
    }                                     // 无向边：back = c
    bool bfs(int s, int t) {              // 分层
        lv.assign(n + 1, -1);
        queue<int> q;
        lv[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int i : g[u]) {
                int v = e[i].to;
                if (e[i].c <= 0 || lv[v] >= 0) continue;
                lv[v] = lv[u] + 1; q.push(v);
            }
        }
        return lv[t] >= 0;
    }
    ll dfs(int u, int t, ll in) {         // 最多送 in，返回送到的
        if (u == t) return in;
        ll out = 0;
        for (int& k = cur[u]; k < (int)g[u].size(); k++) {
            int i = g[u][k], v = e[i].to;
            if (e[i].c <= 0 || lv[v] != lv[u] + 1) continue;
            ll x = dfs(v, t, min(in - out, e[i].c));
            e[i].c -= x; e[i ^ 1].c += x; out += x;
            if (out == in) break;         // 送完了就停，k 不要加
        }
        return out;
    }
    ll flow(int s, int t) {
        ll r = 0;
        while (bfs(s, t)) {
            cur.assign(n + 1, 0);
            r += dfs(s, t, INF);
        }
        return r;
    }
};
// ===== 板子到这里 =====

int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        int n, A, B;
        cin >> n >> A >> B;
        // 编号：场地 1..A，比赛的入口 A+1..A+n，出口 A+n+1..A+2n，裁判 A+2n+1..A+2n+B
        int s = 0, t = A + 2 * n + B + 1;
        Dinic D(t);
        for (int j = 1; j <= A; j++) { ll a; cin >> a; D.add(s, j, a); }
        for (int j = 1; j <= B; j++) { ll b; cin >> b; D.add(A + 2 * n + j, t, b); }
        for (int i = 1; i <= n; i++) {
            int in = A + i, out = A + i, x, y, j;  // 错在这里：一场比赛只用了一个点
            cin >> x;
            while (x--) { cin >> j; D.add(j, in, 1); }
            cin >> y;
            while (y--) { cin >> j; D.add(out, A + 2 * n + j, 1); }
        }
        cout << D.flow(s, t) << '\n';
    }
    return 0;
}

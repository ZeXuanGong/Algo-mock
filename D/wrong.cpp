// 预期错误解法：先只用管道做最小生成树，再在每一片里挑最便宜的一台热水机。
// 错在以为一片只要一台：多装一台有时比多铺一条管道便宜。样例会输出 22，应该是 19。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int fa[100005], c[100005];
int find(int x) { while (fa[x] != x) x = fa[x] = fa[fa[x]]; return x; }
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) { cin >> c[i]; fa[i] = i; }
    vector<array<int, 3> > e(m);
    for (auto& x : e) cin >> x[1] >> x[2] >> x[0];
    sort(e.begin(), e.end());
    ll sum = 0;
    for (auto& x : e) {
        int a = find(x[1]), b = find(x[2]);
        if (a == b) continue;
        fa[a] = b; c[b] = min(c[a], c[b]); sum += x[0];
    }
    for (int i = 1; i <= n; i++) if (find(i) == i) sum += c[i];
    cout << sum << '\n';
    return 0;
}

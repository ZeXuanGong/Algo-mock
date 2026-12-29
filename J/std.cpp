#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, int> pli;
const ll INF = 1e18;
const int N = 200005;

int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n, m, k;
    cin >> n >> m >> k;
    priority_queue<pii> q;                         // (现在的价格, 还能用几张)，贵的先出来
    ll sum = 0;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        sum += a;
        q.push(pii(a, k));
    }
    while (m > 0 && !q.empty()) {                  // 券可能用不完，q 会空
        int a = q.top().first, r = q.top().second;
        q.pop(); m--;
        sum -= a - a / 2;                          // 省下多少
        if (r > 1) q.push(pii(a / 2, r - 1));      // 还能用，放回去
    }
    cout << sum << '\n';
    return 0;
}

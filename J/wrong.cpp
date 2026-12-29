// 预期错误解法：每次都给最贵的用，可是没有管“一件最多用 k 张”。
// 样例会输出 36（100 元的用了 3 张），应该是 41。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n, m, k;
    cin >> n >> m >> k;
    priority_queue<int> q;
    ll sum = 0;
    while (n--) { int a; cin >> a; sum += a; q.push(a); }
    while (m--) {
        int a = q.top();
        q.pop();
        sum -= a - a / 2;
        q.push(a / 2);
    }
    cout << sum << '\n';
    return 0;
}

// 预期错误解法：贪心，每一排能站几个就站几个。
// 样例第一组：第一排站满 3 个人不扣分，可是第二排只站得下一个 7，扣 9 分；应该是 5 分。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        int n; ll M;
        cin >> n >> M;
        ll sum = 0, len = -1;
        while (n--) {
            ll w;
            cin >> w;
            if (len + 1 + w > M) { sum += (M - len) * (M - len); len = -1; }
            len += 1 + w;
        }
        cout << sum << '\n';
    }
    return 0;
}

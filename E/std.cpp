#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, int> pli;
const ll INF = 1e18;
const int N = 200005;

int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        int n; ll M;
        cin >> n >> M;
        vector<ll> w(n + 1), f(n + 1, INF);
        for (int i = 1; i <= n; i++) cin >> w[i];
        f[0] = 0;                                  // f[i]：前 i 个人排好，最少扣几分
        for (int i = 1; i <= n; i++) {
            ll len = -1;                           // 第 j 到第 i 个人站一排有多宽
            for (int j = i; j >= 1; j--) {         // 最后一排从第 j 个人开始
                len += w[j] + 1;                   // 每次只加多进来的这一个人
                if (len > M) break;                // 站不下了，再往前更站不下
                ll r = M - len;
                f[i] = min(f[i], f[j - 1] + (i == n ? 0 : r * r));
            }
        }
        cout << f[n] << '\n';
    }
    return 0;
}

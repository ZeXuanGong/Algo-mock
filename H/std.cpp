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
        int n, X;
        cin >> n >> X;
        vector<ll> f(X + 1, 0);                    // f[c]：前几类各买一件，不超过 c 元，最高多少分
        while (n--) {
            int k;
            cin >> k;
            vector<ll> h(X + 1, -INF);             // 加上这一类以后；一件都买不起就是 -INF
            while (k--) {
                int p; ll v;
                cin >> p >> v;
                for (int c = p; c <= X; c++)
                    h[c] = max(h[c], f[c - p] + v);    // 从 f 来：这一类还没买过
            }
            f = h;
        }
        cout << (f[X] < 0 ? -1 : f[X]) << '\n';
    }
    return 0;
}

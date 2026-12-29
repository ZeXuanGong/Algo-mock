#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, int> pli;
const ll INF = 1e18;
const int N = 200005;

// ===== 册子 13.1（第 43 页），原样抄 =====
vector<int> getPi(const string& p) {      // 前缀函数，从 0 数
    int m = p.size();                     // pi[i]：p[0..i] 里最长的
    vector<int> pi(m, 0);                 // “开头 = 结尾”有多长
    for (int i = 1, k = 0; i < m; i++) {
        while (k > 0 && p[k] != p[i]) k = pi[k - 1];
        if (p[k] == p[i]) k++;
        pi[i] = k;
    }
    return pi;
}
// ===== 板子到这里 =====

int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        string s, t;
        cin >> s >> t;
        vector<int> pi = getPi(t + '#' + s);       // t 放前面：要的是 t 的开头 = s 的结尾
        cout << s.size() + t.size() - pi.back() << '\n';
    }
    return 0;
}

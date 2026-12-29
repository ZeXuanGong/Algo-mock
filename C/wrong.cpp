// 预期错误解法：两个串直接接起来，中间没有隔开。
// s = ab，t = abab 时，接成 ababab，最后一格 π 是 4，比 s 还长，会输出 2，应该是 4。
#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    cin >> T;
    while (T--) {
        string s, t;
        cin >> s >> t;
        string p = t + s;                     // 错在这里，应该是 t + '#' + s
        vector<int> pi(p.size(), 0);
        for (int i = 1, k = 0; i < (int)p.size(); i++) {
            while (k > 0 && p[k] != p[i]) k = pi[k - 1];
            if (p[k] == p[i]) k++;
            pi[i] = k;
        }
        cout << (int)p.size() - pi.back() << '\n';
    }
    return 0;
}

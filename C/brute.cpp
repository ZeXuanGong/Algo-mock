// 暴力解法：叠多长从大到小一个一个试，每次从头比。O(|s| · |t|)，只能过小数据
#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    cin >> T;
    while (T--) {
        string s, t;
        cin >> s >> t;
        int n = s.size(), m = t.size(), k = min(n, m);
        for (; k > 0; k--) {                  // 叠 k 个字符行不行
            bool ok = true;
            for (int i = 0; i < k && ok; i++)
                if (s[n - k + i] != t[i]) ok = false;
            if (ok) break;
        }
        cout << n + m - k << '\n';
    }
    return 0;
}

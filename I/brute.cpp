// 暴力解法：每个 k 都从头数一遍。O(n^2)，n = 2 × 10^5 时要 200 亿次，会超时
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    string s;
    cin >> n >> s;
    int best = 0, bk = 0;
    for (int k = 1; k < n; k++) {
        int c = 0;
        for (int i = 0; i + k < n; i++)
            if (s[i] == 'R' && s[i + k] == 'B') c++;
        if (bk == 0 || c > best) { best = c; bk = k; }
    }
    cout << bk << ' ' << best << '\n';
    return 0;
}

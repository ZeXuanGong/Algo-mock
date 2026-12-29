// 预期错误解法：比较时写了 >=，一样多的时候选成了最大的 k，题目要最小的。样例查不出来。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, int> pli;
const ll INF = 1e18;
const int N = 200005;

// ===== 册子 11.1（第 39 页），原样抄 =====
typedef complex<double> cd;
const double PI = acos(-1.0);
void fft(vector<cd>& a, int sg) {     // sg = -1：逆变换
    int n = a.size();                 // n 必须是 2 的幂
    vector<int> rev(n, 0);
    for (int i = 1; i < n; i++)       // 位逆序：二进制倒过来
        rev[i] = rev[i / 2] / 2 + (i % 2 ? n / 2 : 0);
    for (int i = 0; i < n; i++)
        if (i < rev[i]) swap(a[i], a[rev[i]]);
    vector<cd> w(n / 2 + 1);          // w[k] = ω 的 k 次方
    for (int k = 0; k < n / 2; k++)
        w[k] = polar(1.0, sg * 2 * PI * k / n);
    for (int m = 2; m <= n; m *= 2)   // 每 m 个一组
        for (int k = 0; k < n; k += m)
            for (int j = 0; j < m / 2; j++) {     // 一次蝴蝶
                cd& x = a[k + j]; cd& y = a[k + j + m / 2];
                cd u = x, t = w[n / m * j] * y;
                x = u + t; y = u - t;
            }
    if (sg < 0) for (cd& v : a) v /= n;
}
vector<ll> multiply(const vector<int>& a,
                    const vector<int>& b) {   // 低次在前
    int need = a.size() + b.size() - 1, n = 1;
    while (n < need) n *= 2;          // 装得下乘积
    vector<cd> A(a.begin(), a.end()), B(b.begin(), b.end());
    A.resize(n); B.resize(n);
    fft(A, 1); fft(B, 1);
    for (int i = 0; i < n; i++) A[i] *= B[i];
    fft(A, -1);
    vector<ll> c(need);               // 要四舍五入，不能直接取整
    for (int i = 0; i < need; i++)
        c[i] = llround(A[i].real());
    return c;                         // c[k] 是 x 的 k 次方的系数
}
// ===== 板子到这里 =====

int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n;
    string s;
    cin >> n >> s;
    vector<int> a(n, 0), b(n, 0);
    for (int i = 0; i < n; i++) {
        if (s[i] == 'R') a[n - 1 - i] = 1;         // 红的倒过来放
        else b[i] = 1;
    }
    vector<ll> c = multiply(a, b);                 // (n-1-i) + j = n-1 + (j-i)
    int best = 1;
    for (int k = 2; k < n; k++)
        if (c[n - 1 + k] >= c[n - 1 + best]) best = k;    // 错在这里
    cout << best << ' ' << c[n - 1 + best] << '\n';
    return 0;
}

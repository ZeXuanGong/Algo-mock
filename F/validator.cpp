#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// 一个字符一个字符地读，多一个空格、少一个换行都算不合法
int line = 1;
void die(const string& why) {
#ifdef _WIN32
    system("chcp 65001 > nul");                         // Windows 命令行默认不是 UTF-8，中文会变成乱码
#endif
    fprintf(stderr, "第 %d 行：%s\n", line, why.c_str());
    exit(1);
}
int get() { int c = getchar(); if (c == '\r') c = getchar(); return c; }
int peek() { int c = get(); if (c != EOF) ungetc(c, stdin); return c; }
ll num(ll lo, ll hi, const string& name) {              // 读一个整数，必须在 lo 到 hi 之间
    string s;
    while (peek() == '-' || isdigit(peek())) s += (char)get();
    size_t b = (!s.empty() && s[0] == '-') ? 1 : 0;
    if (s.size() == b || s.size() > 19 || s.find('-', 1) != string::npos) die(name + " 不是整数");
    if (s[b] == '0' && s.size() > 1) die(name + " 有多余的 0");
    ll x = atoll(s.c_str());
    if (x < lo || x > hi) die(name + " = " + s + "，超出范围");
    return x;
}
string word(size_t lo, size_t hi, const string& abc, const string& name) {   // 读一个串，字符都在 abc 里
    string s;
    while (peek() != EOF && peek() != '\n' && peek() != ' ') s += (char)get();
    if (s.size() < lo || s.size() > hi) die(name + " 的长度不对");
    if (s.find_first_not_of(abc) != string::npos) die(name + " 里有不该出现的字符");
    return s;
}
void sp() { if (get() != ' ') die("这里应该正好是一个空格"); }
void nl() { if (get() != '\n') die("这里应该换行"); line++; }
void eof() { if (get() != EOF) die("末尾多了东西"); }

int main() {
    int T = num(1, 5, "T"), sn = 0, sm = 0; nl();
    while (T--) {
        int n = num(2, 100000, "n"); sp();
        int m = num(0, 200000, "m"); nl();
        sn += n; sm += m;
        while (m--) {
            int u = num(1, n, "u"); sp();
            int v = num(1, n, "v"); sp();
            num(1, 1000000000, "w");
            if (u == v) die("u 和 v 一样");
            nl();
        }
    }
    eof();
    if (sn > 200000) die("所有组的 n 加起来超了");
    if (sm > 400000) die("所有组的 m 加起来超了");
    return 0;
}

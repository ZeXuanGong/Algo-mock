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

void list_(int lim, const string& name) {                // 个数，再是那么多个不同的编号
    int k = num(1, lim, name + " 的个数");
    set<int> s;
    while (k--) { sp(); if (!s.insert(num(1, lim, name)).second) die(name + " 有重复"); }
    nl();
}
int main() {
    int T = num(1, 5, "T"); nl();
    while (T--) {
        int n = num(1, 300, "n"); sp();
        int A = num(1, 100, "A"); sp();
        int B = num(1, 100, "B"); nl();
        for (int j = 1; j <= A; j++) { num(1, 100, "a"); if (j < A) sp(); else nl(); }
        for (int j = 1; j <= B; j++) { num(1, 100, "b"); if (j < B) sp(); else nl(); }
        while (n--) { list_(A, "场地"); list_(B, "裁判"); }
    }
    eof();
    return 0;
}

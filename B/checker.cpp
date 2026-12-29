// 特殊评测：checker 输入文件 你的输出 标准答案
// 返回 0 是全对，1 是有错，2 是格式错误（参数次序和返回值都和常用的 testlib 一样）。
// 每行只能有大写字母 A～E，从小到大，不重复，中间没有空格。前 5 行有一行不对就是格式错误。
// 学校 OJ 考试时只查格式，这里顺便把每题对不对也说出来；少选、错选都不得分。
#include <bits/stdc++.h>
using namespace std;
const int N = 5;
int main(int argc, char** argv) {
#ifdef _WIN32
    system("chcp 65001 > nul");       // Windows 命令行默认不是 UTF-8，中文会变成乱码
#endif
    if (argc < 4) { puts("用法：checker 输入文件 你的输出 标准答案"); return 3; }
    ifstream you(argv[2]), ans(argv[3]);
    int ok = 0;
    for (int i = 1; i <= N; i++) {
        string a, b;
        getline(ans, b);
        if (!getline(you, a)) { printf("格式错误：只有 %d 行，要 %d 行\n", i - 1, N); return 2; }
        while (!a.empty() && (a.back() == '\r' || a.back() == ' ')) a.pop_back();
        while (!b.empty() && (b.back() == '\r' || b.back() == ' ')) b.pop_back();
        if (a.empty()) { printf("格式错误：第 %d 行是空的\n", i); return 2; }
        for (size_t j = 0; j < a.size(); j++)
            if (a[j] < 'A' || a[j] > 'E' || (j > 0 && a[j] <= a[j - 1])) {
                printf("格式错误：第 %d 行“%s”\n", i, a.c_str());
                return 2;
            }
        printf("第 %d 题 %s\n", i, a == b ? "对" : "错");
        ok += a == b;
    }
    printf("得分 %d/%d\n", ok, N);
    return ok == N ? 0 : 1;
}

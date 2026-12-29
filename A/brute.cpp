// 暴力解法：用递归输出，和 std 的循环写法不一样，拿来对拍
#include <stdio.h>
void say(int n) {
    if (n == 0) return;
    puts("I will read every problem first.");
    say(n - 1);
}
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 1;
    say(n);
    return 0;
}

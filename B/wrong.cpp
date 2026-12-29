// 预期错误解法：每题都错在最容易错的那个选项上。格式是对的，得分是 0/5。
#include <stdio.h>
int main() {
    puts("AE");       // 忘了 lg(n!) 也是 n lg n
    puts("ABDE");     // 2T(n/4) + √n 忘了多乘一个 lg n
    puts("ABCE");     // π[6] 算成了 3
    puts("BCD");      // 把“平摊 O(1)”当成了“每次 O(1)”
    puts("BCDE");     // 以为最小割只有一种
    return 0;
}

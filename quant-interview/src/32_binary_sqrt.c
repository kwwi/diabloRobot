/*
 * 32 整数平方根（向下取整）
 * 暴力：从 0 往上试。
 * 优化：二分答案。注意 mid*mid 溢出，用除法比较。
 */
#include "qi_test.h"

static int isqrt_brute(int x) {
    int r = 0;
    while ((r + 1) <= x / (r + 1 == 0 ? 1 : r + 1) && (long long)(r + 1) * (r + 1) <= x) r++;
    return r;
}

static int isqrt_bin(int x) {
    if (x < 2) return x;
    int lo = 1, hi = x / 2, ans = 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (mid <= x / mid) {
            ans = mid;
            lo = mid + 1;
        } else hi = mid - 1;
    }
    return ans;
}

int main(void) {
    for (int x = 0; x <= 200; x++) {
        QI_EQ_INT(isqrt_brute(x), isqrt_bin(x));
    }
    QI_EQ_INT(isqrt_bin(8), 2);
    QI_EQ_INT(isqrt_bin(2147395600), 46340);
    QI_EQ_INT(isqrt_bin(2147483647), 46340);
    return qi_report("32_binary_sqrt");
}

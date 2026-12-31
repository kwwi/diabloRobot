/*
 * 31 快速幂 pow(x, n)
 * 暴力：乘 n 次。
 * 优化：二进制分解，O(log n)。处理负指数与 n = INT_MIN。
 */
#include "qi_test.h"
#include <limits.h>
#include <math.h>

static double pow_brute(double x, int n) {
    long long e = n;
    if (e < 0) {
        x = 1 / x;
        e = -e;
    }
    double r = 1;
    for (long long i = 0; i < e; i++) r *= x;
    return r;
}

static double pow_fast(double x, int n) {
    long long e = n;
    if (e < 0) {
        x = 1.0 / x;
        e = -e;
    }
    double r = 1.0;
    while (e) {
        if (e & 1) r *= x;
        x *= x;
        e >>= 1;
    }
    return r;
}

int main(void) {
    QI_NEAR(pow_fast(2.0, 10), 1024.0, 1e-9);
    QI_NEAR(pow_fast(2.0, -2), 0.25, 1e-12);
    QI_NEAR(pow_fast(3.0, 0), 1.0, 0);
    QI_NEAR(pow_fast(0.5, 3), 0.125, 1e-12);
    QI_NEAR(pow_brute(1.5, 8), pow_fast(1.5, 8), 1e-12);
    QI_NEAR(pow_fast(2.0, INT_MIN), pow(2.0, (double)INT_MIN), 0); /* 下溢到 0 */
    QI_NEAR(pow_fast(-2.0, 3), -8.0, 1e-12);
    return qi_report("31_fast_pow");
}

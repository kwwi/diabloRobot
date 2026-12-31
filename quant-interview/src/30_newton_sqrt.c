/*
 * 30 牛顿法求平方根
 * 解 f(x) = x^2 - a = 0，迭代 x <- (x + a/x) / 2。
 * 对比：二分法每次区间减半，收敛线性；牛顿法接近根时二次收敛。
 */
#include "qi_test.h"
#include <math.h>

static double sqrt_binary(double a) {
    if (a < 0) return NAN;
    if (a == 0) return 0;
    double lo = a < 1 ? a : 1;
    double hi = a < 1 ? 1 : a;
    /* 更稳妥的区间 */
    lo = 0;
    hi = a < 1 ? 1 : a;
    for (int i = 0; i < 80; i++) {
        double mid = (lo + hi) / 2;
        if (mid * mid > a) hi = mid;
        else lo = mid;
    }
    return (lo + hi) / 2;
}

static double sqrt_newton(double a) {
    if (a < 0) return NAN;
    if (a == 0) return 0;
    double x = a < 1 ? 1 : a;
    for (int i = 0; i < 20; i++) {
        double nx = 0.5 * (x + a / x);
        if (fabs(nx - x) <= 1e-15 * (1 + fabs(nx))) return nx;
        x = nx;
    }
    return x;
}

int main(void) {
    double xs[] = {0, 1, 2, 4, 9, 0.25, 1e-8, 1e8, 12345.678};
    for (size_t i = 0; i < sizeof(xs) / sizeof(xs[0]); i++) {
        double a = xs[i];
        double n = sqrt_newton(a);
        double b = sqrt_binary(a);
        QI_NEAR(n, sqrt(a), 1e-9 * (1 + sqrt(a)));
        QI_NEAR(b, sqrt(a), 1e-9 * (1 + sqrt(a)));
        QI_NEAR(n, b, 1e-8 * (1 + n));
    }
    QI_CHECK(isnan(sqrt_newton(-1)));
    return qi_report("30_newton_sqrt");
}

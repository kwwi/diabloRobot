/*
 * 33 一元最小二乘线性回归 y = a + b x
 * b = Cov(x,y) / Var(x)，a = mean(y) - b mean(x)。
 * 一次扫描累加即可。对照：正规方程与暴力定义一致。
 */
#include "qi_test.h"
#include <math.h>

static void ols(const double *x, const double *y, int n, double *a, double *b) {
    double sx = 0, sy = 0, sxx = 0, sxy = 0;
    for (int i = 0; i < n; i++) {
        sx += x[i];
        sy += y[i];
        sxx += x[i] * x[i];
        sxy += x[i] * y[i];
    }
    double mx = sx / n, my = sy / n;
    double var = sxx - sx * sx / n;
    double cov = sxy - sx * sy / n;
    *b = var == 0 ? 0 : cov / var;
    *a = my - (*b) * mx;
}

static double sse(const double *x, const double *y, int n, double a, double b) {
    double s = 0;
    for (int i = 0; i < n; i++) {
        double e = y[i] - (a + b * x[i]);
        s += e * e;
    }
    return s;
}

int main(void) {
    double x[] = {1, 2, 3, 4, 5};
    double y[] = {2, 4, 5, 4, 5}; /* 经典例子，斜率 0.6，截距 2.2 */
    double a, b;
    ols(x, y, 5, &a, &b);
    QI_NEAR(b, 0.6, 1e-12);
    QI_NEAR(a, 2.2, 1e-12);

    /* 完美直线 */
    double y2[] = {3, 5, 7, 9, 11};
    ols(x, y2, 5, &a, &b);
    QI_NEAR(b, 2.0, 1e-12);
    QI_NEAR(a, 1.0, 1e-12);
    QI_NEAR(sse(x, y2, 5, a, b), 0, 1e-12);

    /* OLS 残差平方和不应大于随便一条线 */
    ols(x, y, 5, &a, &b);
    QI_CHECK(sse(x, y, 5, a, b) <= sse(x, y, 5, 0, 1) + 1e-12);
    QI_CHECK(sse(x, y, 5, a, b) <= sse(x, y, 5, 2, 0.5) + 1e-12);

    double xc[] = {1, 1, 1};
    double yc[] = {2, 3, 4};
    ols(xc, yc, 3, &a, &b);
    QI_NEAR(b, 0, 0);
    QI_NEAR(a, 3, 1e-12);
    return qi_report("33_ols");
}

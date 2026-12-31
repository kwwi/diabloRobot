/*
 * 09 滚动相关系数
 * 暴力：每个窗口重新算均值、协方差、方差。
 * 优化：维护窗口内 Σx, Σy, Σx^2, Σy^2, Σxy，滑动更新。
 */
#include "qi_test.h"
#include <math.h>

static double corr_window(const double *x, const double *y, int l, int w) {
    double sx = 0, sy = 0, sxx = 0, syy = 0, sxy = 0;
    for (int i = 0; i < w; i++) {
        double a = x[l + i], b = y[l + i];
        sx += a;
        sy += b;
        sxx += a * a;
        syy += b * b;
        sxy += a * b;
    }
    double n = w;
    double cov = sxy - sx * sy / n;
    double vx = sxx - sx * sx / n;
    double vy = syy - sy * sy / n;
    if (vx <= 0 || vy <= 0) return 0;
    return cov / sqrt(vx * vy);
}

static void corr_brute(const double *x, const double *y, int n, int w, double *out) {
    for (int i = 0; i + w <= n; i++) out[i] = corr_window(x, y, i, w);
}

static void corr_fast(const double *x, const double *y, int n, int w, double *out) {
    double sx = 0, sy = 0, sxx = 0, syy = 0, sxy = 0;
    for (int i = 0; i < n; i++) {
        sx += x[i];
        sy += y[i];
        sxx += x[i] * x[i];
        syy += y[i] * y[i];
        sxy += x[i] * y[i];
        if (i >= w) {
            int j = i - w;
            sx -= x[j];
            sy -= y[j];
            sxx -= x[j] * x[j];
            syy -= y[j] * y[j];
            sxy -= x[j] * y[j];
        }
        if (i + 1 >= w) {
            double nn = w;
            double cov = sxy - sx * sy / nn;
            double vx = sxx - sx * sx / nn;
            double vy = syy - sy * sy / nn;
            out[i - w + 1] = (vx <= 0 || vy <= 0) ? 0 : cov / sqrt(vx * vy);
        }
    }
}

int main(void) {
    double x[] = {1, 2, 3, 4, 5, 6, 7, 8};
    double y[] = {2, 4, 6, 8, 10, 12, 14, 16}; /* 完全正相关 */
    double a[8], b[8];
    corr_brute(x, y, 8, 4, a);
    corr_fast(x, y, 8, 4, b);
    for (int i = 0; i < 5; i++) {
        QI_NEAR(a[i], b[i], 1e-9);
        QI_NEAR(b[i], 1.0, 1e-9);
    }

    double z[] = {8, 7, 6, 5, 4, 3, 2, 1};
    corr_brute(x, z, 8, 5, a);
    corr_fast(x, z, 8, 5, b);
    for (int i = 0; i < 4; i++) {
        QI_NEAR(a[i], b[i], 1e-9);
        QI_NEAR(b[i], -1.0, 1e-9);
    }

    double c[] = {1, 1, 1, 1, 1};
    corr_fast(x, c, 5, 3, b);
    QI_NEAR(b[0], 0, 0); /* 方差为 0 */
    return qi_report("09_rolling_corr");
}

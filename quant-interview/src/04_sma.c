/*
 * 04 简单移动平均 SMA
 * 暴力：每个窗口重新求和 O(nW)。
 * 优化：滑动窗口加减，O(n)。
 */
#include "qi_test.h"

static void sma_brute(const double *x, int n, int w, double *out) {
    for (int i = 0; i < n; i++) {
        if (i + 1 < w) {
            out[i] = 0; /* 窗口未满记 0，调用方自行判断 */
            continue;
        }
        double s = 0;
        for (int j = i - w + 1; j <= i; j++) s += x[j];
        out[i] = s / w;
    }
}

static void sma_fast(const double *x, int n, int w, double *out) {
    double s = 0;
    for (int i = 0; i < n; i++) {
        s += x[i];
        if (i >= w) s -= x[i - w];
        out[i] = (i + 1 < w) ? 0 : s / w;
    }
}

int main(void) {
    double x[] = {1, 2, 3, 4, 5, 6, 7};
    int n = 7, w = 3;
    double a[7], b[7];
    sma_brute(x, n, w, a);
    sma_fast(x, n, w, b);
    for (int i = 0; i < n; i++) QI_NEAR(a[i], b[i], 1e-12);
    QI_NEAR(b[2], 2.0, 1e-12);
    QI_NEAR(b[6], 6.0, 1e-12);

    /* W=1 即原序列 */
    sma_fast(x, n, 1, b);
    for (int i = 0; i < n; i++) QI_NEAR(b[i], x[i], 0);

    /* 窗口大于长度：全部为 0 */
    sma_fast(x, n, 10, b);
    for (int i = 0; i < n; i++) QI_NEAR(b[i], 0, 0);
    return qi_report("04_sma");
}

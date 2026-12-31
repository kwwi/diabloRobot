/*
 * 05 指数移动平均 EMA
 * EMA_t = alpha * x_t + (1-alpha) * EMA_{t-1}
 * 暴力：每次从起点重算整段。
 * 优化：递推，每个点 O(1)。
 */
#include "qi_test.h"

static void ema_brute(const double *x, int n, double alpha, double *out) {
    for (int t = 0; t < n; t++) {
        /* 展开：EMA_t = alpha * Σ_{k=0}^{t} (1-alpha)^{t-k} x_k ，首项用 x_0 初始化 */
        double ema = x[0];
        for (int k = 1; k <= t; k++) ema = alpha * x[k] + (1.0 - alpha) * ema;
        out[t] = ema;
    }
}

static void ema_fast(const double *x, int n, double alpha, double *out) {
    if (n == 0) return;
    out[0] = x[0];
    for (int t = 1; t < n; t++) out[t] = alpha * x[t] + (1.0 - alpha) * out[t - 1];
}

int main(void) {
    double x[] = {10, 11, 12, 11, 13, 12.5};
    int n = 6;
    double a[6], b[6];
    ema_brute(x, n, 0.3, a);
    ema_fast(x, n, 0.3, b);
    for (int i = 0; i < n; i++) QI_NEAR(a[i], b[i], 1e-12);
    QI_NEAR(b[0], 10, 0);
    QI_NEAR(b[1], 0.3 * 11 + 0.7 * 10, 1e-12);

    ema_fast(x, n, 1.0, b);
    for (int i = 0; i < n; i++) QI_NEAR(b[i], x[i], 1e-12);

    ema_fast(x, 1, 0.5, b);
    QI_NEAR(b[0], 10, 0);
    return qi_report("05_ema");
}

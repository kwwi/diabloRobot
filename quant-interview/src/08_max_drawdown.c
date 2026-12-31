/*
 * 08 最大回撤
 * 回撤 = (峰值 - 当前净值) / 峰值。最大回撤是历史上这一比例的最大值。
 * 暴力：对每个终点回看此前最高点 O(n^2)。
 * 优化：扫描时维护历史峰值 O(n)。
 */
#include "qi_test.h"

static double mdd_brute(const double *nav, int n) {
    double best = 0;
    for (int i = 0; i < n; i++) {
        double peak = nav[0];
        for (int j = 0; j <= i; j++) if (nav[j] > peak) peak = nav[j];
        if (peak > 0) {
            double dd = (peak - nav[i]) / peak;
            if (dd > best) best = dd;
        }
    }
    return best;
}

static double mdd_fast(const double *nav, int n) {
    if (n <= 0) return 0;
    double peak = nav[0], best = 0;
    for (int i = 0; i < n; i++) {
        if (nav[i] > peak) peak = nav[i];
        if (peak > 0) {
            double dd = (peak - nav[i]) / peak;
            if (dd > best) best = dd;
        }
    }
    return best;
}

int main(void) {
    double nav[] = {100, 120, 90, 130, 80, 85};
    int n = 6;
    QI_NEAR(mdd_brute(nav, n), mdd_fast(nav, n), 1e-12);
    /* 峰值 130 到 80，回撤 50/130 */
    QI_NEAR(mdd_fast(nav, n), 50.0 / 130.0, 1e-12);

    double up[] = {1, 2, 3, 4};
    QI_NEAR(mdd_fast(up, 4), 0, 0);

    double one[] = {10};
    QI_NEAR(mdd_fast(one, 1), 0, 0);

    double down[] = {10, 5, 1};
    QI_NEAR(mdd_fast(down, 3), 0.9, 1e-12);
    return qi_report("08_max_drawdown");
}

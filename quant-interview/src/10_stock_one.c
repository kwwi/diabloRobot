/*
 * 10 买卖股票的最佳时机 I（最多一笔）
 * 暴力：枚举买日卖日 O(n^2)。
 * 优化：扫描时维护历史最低价 O(n)。
 */
#include "qi_test.h"

static int maxprofit_brute(const int *p, int n) {
    int best = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (p[j] - p[i] > best) best = p[j] - p[i];
    return best;
}

static int maxprofit_fast(const int *p, int n) {
    if (n <= 1) return 0;
    int mn = p[0], best = 0;
    for (int i = 1; i < n; i++) {
        if (p[i] - mn > best) best = p[i] - mn;
        if (p[i] < mn) mn = p[i];
    }
    return best;
}

int main(void) {
    int a[] = {7, 1, 5, 3, 6, 4};
    QI_EQ_INT(maxprofit_brute(a, 6), 5);
    QI_EQ_INT(maxprofit_fast(a, 6), 5);

    int b[] = {7, 6, 4, 3, 1};
    QI_EQ_INT(maxprofit_fast(b, 5), 0);

    int c[] = {1};
    QI_EQ_INT(maxprofit_fast(c, 1), 0);

    int d[] = {2, 4, 1};
    QI_EQ_INT(maxprofit_brute(d, 3), maxprofit_fast(d, 3));
    QI_EQ_INT(maxprofit_fast(d, 3), 2);
    return qi_report("10_stock_one");
}

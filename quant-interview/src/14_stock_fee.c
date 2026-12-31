/*
 * 14 含手续费的股票买卖
 * 每笔卖出支付 fee。
 * 暴力：DFS。
 * 优化：DP hold/cash；也可贪心（有效峰谷，差价覆盖费用才交易）。
 */
#include "qi_test.h"

static int dfs(const int *p, int n, int fee, int i, int hold) {
    if (i == n) return 0;
    int best = dfs(p, n, fee, i + 1, hold);
    if (hold) {
        int sell = p[i] - fee + dfs(p, n, fee, i + 1, 0);
        if (sell > best) best = sell;
    } else {
        int buy = -p[i] + dfs(p, n, fee, i + 1, 1);
        if (buy > best) best = buy;
    }
    return best;
}

static int profit_brute(const int *p, int n, int fee) { return dfs(p, n, fee, 0, 0); }

static int profit_dp(const int *p, int n, int fee) {
    if (n == 0) return 0;
    int cash = 0, hold = -p[0];
    for (int i = 1; i < n; i++) {
        int nc = cash > hold + p[i] - fee ? cash : hold + p[i] - fee;
        int nh = hold > cash - p[i] ? hold : cash - p[i];
        cash = nc;
        hold = nh;
    }
    return cash;
}

int main(void) {
    int a[] = {1, 3, 2, 8, 4, 9};
    QI_EQ_INT(profit_brute(a, 6, 2), 8);
    QI_EQ_INT(profit_dp(a, 6, 2), 8);

    int b[] = {1, 3, 7, 5, 10, 3};
    QI_EQ_INT(profit_dp(b, 6, 3), 6);

    unsigned seed = 11;
    for (int t = 0; t < 20; t++) {
        int p[8];
        for (int i = 0; i < 8; i++) {
            seed = seed * 1103515245u + 12345u;
            p[i] = (int)(seed % 12);
        }
        QI_EQ_INT(profit_brute(p, 8, 2), profit_dp(p, 8, 2));
    }
    return qi_report("14_stock_fee");
}

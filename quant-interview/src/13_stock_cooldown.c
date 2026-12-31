/*
 * 13 含冷冻期的股票买卖
 * 卖出后第二天不能买。
 * 暴力：三状态 DFS。
 * 优化：DP，状态为持有 / 刚卖（冷冻） / 空仓可买。
 */
#include "qi_test.h"

static int dfs(const int *p, int n, int i, int state) {
    /* state: 0 可买, 1 持有, 2 冷冻 */
    if (i == n) return 0;
    int best = dfs(p, n, i + 1, state == 2 ? 0 : state);
    if (state == 0) {
        int buy = -p[i] + dfs(p, n, i + 1, 1);
        if (buy > best) best = buy;
    } else if (state == 1) {
        int sell = p[i] + dfs(p, n, i + 1, 2);
        if (sell > best) best = sell;
    }
    return best;
}

static int profit_brute(const int *p, int n) { return dfs(p, n, 0, 0); }

static int profit_dp(const int *p, int n) {
    if (n == 0) return 0;
    int hold = -p[0];
    int sold = 0; /* 当天刚卖，利润含卖出 */
    int rest = 0;
    for (int i = 1; i < n; i++) {
        int prev_hold = hold, prev_sold = sold, prev_rest = rest;
        hold = prev_hold > prev_rest - p[i] ? prev_hold : prev_rest - p[i];
        sold = prev_hold + p[i];
        rest = prev_rest > prev_sold ? prev_rest : prev_sold;
    }
    int ans = sold > rest ? sold : rest;
    return ans;
}

int main(void) {
    int a[] = {1, 2, 3, 0, 2};
    QI_EQ_INT(profit_brute(a, 5), 3);
    QI_EQ_INT(profit_dp(a, 5), 3);

    int b[] = {1};
    QI_EQ_INT(profit_dp(b, 1), 0);

    int c[] = {2, 1, 4};
    QI_EQ_INT(profit_brute(c, 3), profit_dp(c, 3));

    unsigned seed = 9;
    for (int t = 0; t < 25; t++) {
        int p[9];
        for (int i = 0; i < 9; i++) {
            seed = seed * 1664525u + 1013904223u;
            p[i] = 1 + (int)(seed % 15);
        }
        QI_EQ_INT(profit_brute(p, 9), profit_dp(p, 9));
    }
    return qi_report("13_stock_cooldown");
}

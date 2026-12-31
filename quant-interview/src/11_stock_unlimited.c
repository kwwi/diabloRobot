/*
 * 11 买卖股票 II（无限次，不能同时持有多笔）
 * 暴力：递归决定每天买/卖/持有。
 * 优化 1：DP，hold / cash 两个状态。
 * 优化 2：贪心，吃掉每一段上涨。
 */
#include "qi_test.h"

static int rec(const int *p, int n, int i, int hold) {
    if (i == n) return 0;
    int skip = rec(p, n, i + 1, hold);
    if (hold) {
        int sell = p[i] + rec(p, n, i + 1, 0);
        return skip > sell ? skip : sell;
    }
    int buy = -p[i] + rec(p, n, i + 1, 1);
    return skip > buy ? skip : buy;
}

static int profit_brute(const int *p, int n) { return rec(p, n, 0, 0); }

static int profit_dp(const int *p, int n) {
    if (n == 0) return 0;
    int cash = 0, hold = -p[0];
    for (int i = 1; i < n; i++) {
        int ncash = cash > hold + p[i] ? cash : hold + p[i];
        int nhold = hold > cash - p[i] ? hold : cash - p[i];
        cash = ncash;
        hold = nhold;
    }
    return cash;
}

static int profit_greedy(const int *p, int n) {
    int s = 0;
    for (int i = 1; i < n; i++) if (p[i] > p[i - 1]) s += p[i] - p[i - 1];
    return s;
}

int main(void) {
    int a[] = {7, 1, 5, 3, 6, 4};
    QI_EQ_INT(profit_brute(a, 6), 7);
    QI_EQ_INT(profit_dp(a, 6), 7);
    QI_EQ_INT(profit_greedy(a, 6), 7);

    int b[] = {1, 2, 3, 4, 5};
    QI_EQ_INT(profit_greedy(b, 5), 4);

    int c[] = {7, 6, 4, 3, 1};
    QI_EQ_INT(profit_dp(c, 5), 0);

    int d[] = {3};
    QI_EQ_INT(profit_dp(d, 1), 0);
    return qi_report("11_stock_unlimited");
}

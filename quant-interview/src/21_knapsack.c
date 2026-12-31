/*
 * 21 0-1 背包（仓位/资金约束下的离散选择）
 * 每件物品最多选一次，容量 W，最大化价值。
 * 暴力：每件选或不选，O(2^n)。
 * 优化：DP，一维滚动数组，注意容量必须倒序。
 */
#include "qi_test.h"

static int knapsack_rec(const int *w, const int *v, int n, int i, int cap) {
    if (i == n || cap == 0) return 0;
    int skip = knapsack_rec(w, v, n, i + 1, cap);
    int take = 0;
    if (w[i] <= cap) take = v[i] + knapsack_rec(w, v, n, i + 1, cap - w[i]);
    return skip > take ? skip : take;
}

static int knapsack_dp(const int *w, const int *v, int n, int cap) {
    int dp[128] = {0};
    for (int i = 0; i < n; i++) {
        for (int c = cap; c >= w[i]; c--) {
            int cand = dp[c - w[i]] + v[i];
            if (cand > dp[c]) dp[c] = cand;
        }
    }
    return dp[cap];
}

int main(void) {
    int w[] = {2, 3, 4, 5};
    int v[] = {3, 4, 5, 6};
    QI_EQ_INT(knapsack_rec(w, v, 4, 0, 5), 7);
    QI_EQ_INT(knapsack_dp(w, v, 4, 5), 7);

    QI_EQ_INT(knapsack_dp(w, v, 4, 0), 0);
    QI_EQ_INT(knapsack_dp(w, v, 4, 1), 0);

    unsigned seed = 13;
    for (int t = 0; t < 20; t++) {
        int ww[8], vv[8];
        for (int i = 0; i < 8; i++) {
            seed = seed * 1103515245u + 12345u;
            ww[i] = 1 + (int)(seed % 6);
            seed = seed * 1103515245u + 12345u;
            vv[i] = 1 + (int)(seed % 10);
        }
        QI_EQ_INT(knapsack_rec(ww, vv, 8, 0, 12), knapsack_dp(ww, vv, 8, 12));
    }
    return qi_report("21_knapsack");
}

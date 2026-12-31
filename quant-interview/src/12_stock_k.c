/*
 * 12 最多完成 k 笔交易
 * 暴力：DFS 枚举买卖点，限制交易次数。
 * 优化：DP[t][i] = 前 i 天最多 t 笔的最大利润。
 * 当 k >= n/2 时退化为无限次。
 */
#include "qi_test.h"
#include <limits.h>
#include <string.h>

static int dfs(const int *p, int n, int i, int k, int hold) {
    if (i == n || (k == 0 && !hold)) return 0;
    int best = dfs(p, n, i + 1, k, hold);
    if (hold) {
        int sell = p[i] + dfs(p, n, i + 1, k, 0);
        if (sell > best) best = sell;
    } else if (k > 0) {
        int buy = -p[i] + dfs(p, n, i + 1, k - 1, 1);
        if (buy > best) best = buy;
    }
    return best;
}

static int profit_brute(const int *p, int n, int k) { return dfs(p, n, 0, k, 0); }

static int profit_unlimited(const int *p, int n) {
    int s = 0;
    for (int i = 1; i < n; i++) if (p[i] > p[i - 1]) s += p[i] - p[i - 1];
    return s;
}

static int profit_dp(const int *p, int n, int k) {
    if (n <= 1 || k <= 0) return 0;
    if (k >= n / 2) return profit_unlimited(p, n);
    /* dp[t][i] */
    int dp[16][256];
    memset(dp, 0, sizeof(dp));
    for (int t = 1; t <= k; t++) {
        int max_after_buy = INT_MIN / 4; /* -price 的最大值，即最小买入成本的相反数 */
        for (int i = 0; i < n; i++) {
            if (i > 0) dp[t][i] = dp[t][i - 1];
            /* 在 i 卖出：利润 = p[i] + max_{j<=i} (dp[t-1][j] - p[j]) 的一种写法：
               维护 max(dp[t-1][i-1] - p[i]) 在买入时 */
            if (i > 0) {
                int cand = max_after_buy + p[i];
                if (cand > dp[t][i]) dp[t][i] = cand;
            }
            int buy_state = (i == 0 ? 0 : dp[t - 1][i - 1]) - p[i];
            /* 第 0 天之前利润为 0 */
            if (i == 0) buy_state = -p[0];
            if (buy_state > max_after_buy) max_after_buy = buy_state;
        }
    }
    return dp[k][n - 1];
}

int main(void) {
    int a[] = {2, 4, 1};
    QI_EQ_INT(profit_brute(a, 3, 2), 2);
    QI_EQ_INT(profit_dp(a, 3, 2), 2);

    int b[] = {3, 2, 6, 5, 0, 3};
    QI_EQ_INT(profit_brute(b, 6, 2), 7);
    QI_EQ_INT(profit_dp(b, 6, 2), 7);

    int c[] = {1, 2, 3, 4, 5};
    QI_EQ_INT(profit_dp(c, 5, 2), 4); /* k 足够大，等于无限次 */

    QI_EQ_INT(profit_dp(c, 5, 0), 0);

    unsigned seed = 3;
    for (int t = 0; t < 20; t++) {
        int p[8];
        for (int i = 0; i < 8; i++) {
            seed = seed * 1103515245u + 12345u;
            p[i] = 1 + (int)(seed % 20);
        }
        for (int k = 1; k <= 3; k++) {
            QI_EQ_INT(profit_brute(p, 8, k), profit_dp(p, 8, k));
        }
    }
    return qi_report("12_stock_k");
}

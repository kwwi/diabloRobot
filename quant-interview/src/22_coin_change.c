/*
 * 22 零钱兑换（最少硬币数；也可看成离散面额凑单）
 * 暴力：DFS 枚举每枚硬币用多少。
 * 优化：完全背包 DP，dp[x] = min(dp[x-c] + 1)。
 */
#include "qi_test.h"
#include <limits.h>

static int dfs(const int *c, int m, int remain) {
    if (remain == 0) return 0;
    if (remain < 0) return INT_MAX / 4;
    int best = INT_MAX / 4;
    for (int i = 0; i < m; i++) {
        int sub = dfs(c, m, remain - c[i]);
        if (sub + 1 < best) best = sub + 1;
    }
    return best;
}

static int coin_brute(const int *c, int m, int amount) {
    if (amount == 0) return 0;
    int r = dfs(c, m, amount);
    return r >= INT_MAX / 8 ? -1 : r;
}

static int coin_dp(const int *c, int m, int amount) {
    int dp[512];
    for (int i = 0; i <= amount; i++) dp[i] = INT_MAX / 4;
    dp[0] = 0;
    for (int x = 1; x <= amount; x++) {
        for (int i = 0; i < m; i++) {
            if (c[i] <= x && dp[x - c[i]] + 1 < dp[x]) dp[x] = dp[x - c[i]] + 1;
        }
    }
    return dp[amount] >= INT_MAX / 8 ? -1 : dp[amount];
}

int main(void) {
    int c[] = {1, 2, 5};
    QI_EQ_INT(coin_dp(c, 3, 11), 3);
    QI_EQ_INT(coin_brute(c, 3, 11), 3);

    int d[] = {2};
    QI_EQ_INT(coin_dp(d, 1, 3), -1);
    QI_EQ_INT(coin_dp(c, 3, 0), 0);

    int e[] = {1, 3, 4};
    QI_EQ_INT(coin_brute(e, 3, 6), coin_dp(e, 3, 6));
    QI_EQ_INT(coin_dp(e, 3, 6), 2);
    return qi_report("22_coin_change");
}

/*
 * 24 编辑距离（字符串对齐、模糊匹配订单号）
 * 暴力：递归尝试插入/删除/替换。
 * 优化：DP。
 */
#include "qi_test.h"
#include <string.h>

static int min3(int a, int b, int c) {
    int m = a < b ? a : b;
    return m < c ? m : c;
}

static int ed_rec(const char *a, const char *b, int i, int j) {
    if (i == 0) return j;
    if (j == 0) return i;
    if (a[i - 1] == b[j - 1]) return ed_rec(a, b, i - 1, j - 1);
    return 1 + min3(ed_rec(a, b, i - 1, j), ed_rec(a, b, i, j - 1), ed_rec(a, b, i - 1, j - 1));
}

static int ed_dp(const char *a, const char *b) {
    int n = (int)strlen(a), m = (int)strlen(b);
    int dp[64][64];
    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1]) dp[i][j] = dp[i - 1][j - 1];
            else dp[i][j] = 1 + min3(dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]);
        }
    }
    return dp[n][m];
}

int main(void) {
    QI_EQ_INT(ed_dp("horse", "ros"), 3);
    QI_EQ_INT(ed_rec("horse", "ros", 5, 3), 3);
    QI_EQ_INT(ed_dp("intention", "execution"), 5);
    QI_EQ_INT(ed_dp("", "abc"), 3);
    QI_EQ_INT(ed_dp("abc", "abc"), 0);
    QI_EQ_INT(ed_rec("abc", "yabd", 3, 4), ed_dp("abc", "yabd"));
    return qi_report("24_edit_distance");
}

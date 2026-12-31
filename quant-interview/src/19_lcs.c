/*
 * 19 最长公共子序列 LCS（非凸面经出现过）
 * 暴力：枚举子序列，指数级。
 * 优化：DP，dp[i][j] = s1[0..i) 与 s2[0..j) 的 LCS 长度。
 */
#include "qi_test.h"
#include <string.h>

static int lcs_rec(const char *a, const char *b, int i, int j) {
    if (i == 0 || j == 0) return 0;
    if (a[i - 1] == b[j - 1]) return 1 + lcs_rec(a, b, i - 1, j - 1);
    int x = lcs_rec(a, b, i - 1, j);
    int y = lcs_rec(a, b, i, j - 1);
    return x > y ? x : y;
}

static int lcs_brute(const char *a, const char *b) {
    return lcs_rec(a, b, (int)strlen(a), (int)strlen(b));
}

static int lcs_dp(const char *a, const char *b, char *out) {
    int n = (int)strlen(a), m = (int)strlen(b);
    int dp[64][64];
    for (int i = 0; i <= n; i++) dp[i][0] = 0;
    for (int j = 0; j <= m; j++) dp[0][j] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1]) dp[i][j] = dp[i - 1][j - 1] + 1;
            else dp[i][j] = dp[i - 1][j] > dp[i][j - 1] ? dp[i - 1][j] : dp[i][j - 1];
        }
    }
    if (out) {
        int i = n, j = m, k = dp[n][m];
        out[k] = 0;
        while (i > 0 && j > 0) {
            if (a[i - 1] == b[j - 1]) {
                out[--k] = a[i - 1];
                i--;
                j--;
            } else if (dp[i - 1][j] >= dp[i][j - 1]) i--;
            else j--;
        }
    }
    return dp[n][m];
}

int main(void) {
    char buf[64];
    QI_EQ_INT(lcs_brute("abcde", "ace"), 3);
    QI_EQ_INT(lcs_dp("abcde", "ace", buf), 3);
    QI_CHECK(strcmp(buf, "ace") == 0);

    QI_EQ_INT(lcs_dp("abc", "abc", buf), 3);
    QI_EQ_INT(lcs_dp("abc", "def", buf), 0);
    QI_EQ_INT(lcs_dp("", "abc", buf), 0);
    QI_EQ_INT(lcs_brute("AGGTAB", "GXTXAYB"), lcs_dp("AGGTAB", "GXTXAYB", buf));
    QI_EQ_INT(lcs_dp("AGGTAB", "GXTXAYB", buf), 4);
    return qi_report("19_lcs");
}

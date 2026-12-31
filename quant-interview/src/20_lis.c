/*
 * 20 最长递增子序列 LIS（例如最长连续创新高的交易日结构）
 * 暴力：DP O(n^2)，lis[i] = 1 + max lis[j] (j<i, a[j]<a[i])。
 * 优化：耐心排序 + 二分，维护长度为 len 的递增子序列的最小结尾，O(n log n)。
 */
#include "qi_test.h"

static int lis_n2(const int *a, int n) {
    if (n == 0) return 0;
    int dp[256];
    int best = 1;
    for (int i = 0; i < n; i++) {
        dp[i] = 1;
        for (int j = 0; j < i; j++) {
            if (a[j] < a[i] && dp[j] + 1 > dp[i]) dp[i] = dp[j] + 1;
        }
        if (dp[i] > best) best = dp[i];
    }
    return best;
}

static int lis_nlogn(const int *a, int n) {
    int tail[256];
    int len = 0;
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = len;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (tail[mid] < a[i]) lo = mid + 1;
            else hi = mid;
        }
        tail[lo] = a[i];
        if (lo == len) len++;
    }
    return len;
}

int main(void) {
    int a[] = {10, 9, 2, 5, 3, 7, 101, 18};
    QI_EQ_INT(lis_n2(a, 8), 4);
    QI_EQ_INT(lis_nlogn(a, 8), 4);

    int b[] = {0, 1, 0, 3, 2, 3};
    QI_EQ_INT(lis_n2(b, 6), lis_nlogn(b, 6));
    QI_EQ_INT(lis_nlogn(b, 6), 4);

    int c[] = {7, 7, 7, 7};
    QI_EQ_INT(lis_nlogn(c, 4), 1);

    int d[] = {1};
    QI_EQ_INT(lis_nlogn(d, 1), 1);
    QI_EQ_INT(lis_nlogn(d, 0), 0);

    unsigned seed = 5;
    for (int t = 0; t < 30; t++) {
        int x[25];
        for (int i = 0; i < 25; i++) {
            seed = seed * 1103515245u + 12345u;
            x[i] = (int)(seed % 30);
        }
        QI_EQ_INT(lis_n2(x, 25), lis_nlogn(x, 25));
    }
    return qi_report("20_lis");
}

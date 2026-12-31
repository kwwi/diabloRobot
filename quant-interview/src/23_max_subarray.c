/*
 * 23 最大子数组和（连续一段交易的最大累计盈亏）
 * 暴力：枚举左右端点 O(n^2)（前缀和后仍是 O(n^2) 若再枚举）。
 * 优化：Kadane，O(n)。
 */
#include "qi_test.h"

static int maxsub_brute(const int *a, int n) {
    int best = a[0];
    for (int i = 0; i < n; i++) {
        int s = 0;
        for (int j = i; j < n; j++) {
            s += a[j];
            if (s > best) best = s;
        }
    }
    return best;
}

static int maxsub_kadane(const int *a, int n) {
    int best = a[0], cur = a[0];
    for (int i = 1; i < n; i++) {
        cur = a[i] > cur + a[i] ? a[i] : cur + a[i];
        if (cur > best) best = cur;
    }
    return best;
}

int main(void) {
    int a[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    QI_EQ_INT(maxsub_brute(a, 9), 6);
    QI_EQ_INT(maxsub_kadane(a, 9), 6);

    int b[] = {1};
    QI_EQ_INT(maxsub_kadane(b, 1), 1);

    int c[] = {-3, -1, -2};
    QI_EQ_INT(maxsub_brute(c, 3), -1);
    QI_EQ_INT(maxsub_kadane(c, 3), -1);

    int d[] = {5, 4, -1, 7, 8};
    QI_EQ_INT(maxsub_kadane(d, 5), 23);
    return qi_report("23_max_subarray");
}

/*
 * 06 滑动窗口最大值（滚动最高价）
 * 暴力：每个窗口扫一遍 O(nW)。
 * 优化：单调递减队列，均摊 O(n)。
 */
#include "qi_test.h"

static void swmax_brute(const int *x, int n, int w, int *out) {
    for (int i = 0; i + w <= n; i++) {
        int m = x[i];
        for (int j = 1; j < w; j++) if (x[i + j] > m) m = x[i + j];
        out[i] = m;
    }
}

static void swmax_fast(const int *x, int n, int w, int *out) {
    int dq[4096]; /* 存下标，对应值单调递减 */
    int head = 0, tail = 0;
    int k = 0;
    for (int i = 0; i < n; i++) {
        while (head < tail && dq[head] <= i - w) head++;
        while (head < tail && x[dq[tail - 1]] <= x[i]) tail--;
        dq[tail++] = i;
        if (i + 1 >= w) out[k++] = x[dq[head]];
    }
}

int main(void) {
    int x[] = {1, 3, -1, -3, 5, 3, 6, 7};
    int n = 8, w = 3;
    int a[8], b[8];
    swmax_brute(x, n, w, a);
    swmax_fast(x, n, w, b);
    int m = n - w + 1;
    for (int i = 0; i < m; i++) QI_EQ_INT(a[i], b[i]);
    int expect[] = {3, 3, 5, 5, 6, 7};
    for (int i = 0; i < 6; i++) QI_EQ_INT(b[i], expect[i]);

    int y[] = {9, 8, 7, 6};
    swmax_fast(y, 4, 1, b);
    for (int i = 0; i < 4; i++) QI_EQ_INT(b[i], y[i]);
    swmax_fast(y, 4, 4, b);
    QI_EQ_INT(b[0], 9);

    int z[] = {1, 1, 1, 1};
    swmax_brute(z, 4, 2, a);
    swmax_fast(z, 4, 2, b);
    for (int i = 0; i < 3; i++) QI_EQ_INT(a[i], b[i]);
    return qi_report("06_sliding_window_max");
}

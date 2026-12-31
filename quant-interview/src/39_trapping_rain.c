/*
 * 39 接雨水
 * 暴力：对每个位置向左向右找最高柱，水量 = min(L,R) - h[i]。
 * 优化 1：预处理左右最高，O(n) 时间 O(n) 空间。
 * 优化 2：双指针，O(n) 时间 O(1) 空间。
 */
#include "qi_test.h"

static int trap_brute(const int *h, int n) {
    int ans = 0;
    for (int i = 0; i < n; i++) {
        int L = 0, R = 0;
        for (int j = 0; j <= i; j++) if (h[j] > L) L = h[j];
        for (int j = i; j < n; j++) if (h[j] > R) R = h[j];
        int w = (L < R ? L : R) - h[i];
        if (w > 0) ans += w;
    }
    return ans;
}

static int trap_prep(const int *h, int n) {
    if (n == 0) return 0;
    int left[256], right[256];
    left[0] = h[0];
    for (int i = 1; i < n; i++) left[i] = left[i - 1] > h[i] ? left[i - 1] : h[i];
    right[n - 1] = h[n - 1];
    for (int i = n - 2; i >= 0; i--) right[i] = right[i + 1] > h[i] ? right[i + 1] : h[i];
    int ans = 0;
    for (int i = 0; i < n; i++) {
        int w = (left[i] < right[i] ? left[i] : right[i]) - h[i];
        if (w > 0) ans += w;
    }
    return ans;
}

static int trap_two(const int *h, int n) {
    int l = 0, r = n - 1, L = 0, R = 0, ans = 0;
    while (l < r) {
        if (h[l] < h[r]) {
            if (h[l] >= L) L = h[l];
            else ans += L - h[l];
            l++;
        } else {
            if (h[r] >= R) R = h[r];
            else ans += R - h[r];
            r--;
        }
    }
    return ans;
}

int main(void) {
    int a[] = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    QI_EQ_INT(trap_brute(a, 12), 6);
    QI_EQ_INT(trap_prep(a, 12), 6);
    QI_EQ_INT(trap_two(a, 12), 6);

    int b[] = {4, 2, 0, 3, 2, 5};
    QI_EQ_INT(trap_two(b, 6), 9);

    int c[] = {1, 2, 3};
    QI_EQ_INT(trap_two(c, 3), 0);

    int d[] = {3};
    QI_EQ_INT(trap_prep(d, 1), 0);
    QI_EQ_INT(trap_brute(d, 1), trap_two(d, 1));
    return qi_report("39_trapping_rain");
}

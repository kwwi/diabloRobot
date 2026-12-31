/*
 * 48 只出现一次的数字（其余都出现两次）
 * 暴力：哈希计数。
 * 优化：全部异或，成对抵消，O(n) 时间 O(1) 空间。
 */
#include "qi_test.h"

static int single_hash(const int *a, int n) {
    for (int i = 0; i < n; i++) {
        int cnt = 0;
        for (int j = 0; j < n; j++) if (a[j] == a[i]) cnt++;
        if (cnt == 1) return a[i];
    }
    return 0;
}

static int single_xor(const int *a, int n) {
    int x = 0;
    for (int i = 0; i < n; i++) x ^= a[i];
    return x;
}

int main(void) {
    int a[] = {2, 2, 1};
    QI_EQ_INT(single_hash(a, 3), 1);
    QI_EQ_INT(single_xor(a, 3), 1);

    int b[] = {4, 1, 2, 1, 2};
    QI_EQ_INT(single_xor(b, 5), 4);

    int c[] = {1};
    QI_EQ_INT(single_xor(c, 1), 1);

    int d[] = {-1, -1, -7, 3, 3};
    QI_EQ_INT(single_hash(d, 5), single_xor(d, 5));
    QI_EQ_INT(single_xor(d, 5), -7);
    return qi_report("48_single_number");
}

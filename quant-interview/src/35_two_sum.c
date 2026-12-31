/*
 * 35 两数之和
 * 暴力：双重循环 O(n^2)。
 * 优化：哈希表存已见过的值，O(n)。
 */
#include "qi_test.h"

#define HSIZE 2048

static int two_sum_brute(const int *a, int n, int target, int *i, int *j) {
    for (int x = 0; x < n; x++)
        for (int y = x + 1; y < n; y++)
            if (a[x] + a[y] == target) {
                *i = x;
                *j = y;
                return 1;
            }
    return 0;
}

static int two_sum_hash(const int *a, int n, int target, int *oi, int *oj) {
    int key[HSIZE];
    int val[HSIZE];
    char used[HSIZE];
    for (int i = 0; i < HSIZE; i++) used[i] = 0;
    for (int i = 0; i < n; i++) {
        int need = target - a[i];
        unsigned h = (unsigned)need * 2654435761u;
        for (int k = 0; k < HSIZE; k++) {
            int p = (int)((h + (unsigned)k) % HSIZE);
            if (!used[p]) break;
            if (key[p] == need) {
                *oi = val[p];
                *oj = i;
                return 1;
            }
        }
        h = (unsigned)a[i] * 2654435761u;
        for (int k = 0; k < HSIZE; k++) {
            int p = (int)((h + (unsigned)k) % HSIZE);
            if (!used[p]) {
                used[p] = 1;
                key[p] = a[i];
                val[p] = i;
                break;
            }
        }
    }
    return 0;
}

int main(void) {
    int a[] = {2, 7, 11, 15};
    int i, j;
    QI_EQ_INT(two_sum_brute(a, 4, 9, &i, &j), 1);
    QI_EQ_INT(a[i] + a[j], 9);
    QI_EQ_INT(two_sum_hash(a, 4, 9, &i, &j), 1);
    QI_EQ_INT(a[i] + a[j], 9);

    int b[] = {3, 2, 4};
    QI_EQ_INT(two_sum_hash(b, 3, 6, &i, &j), 1);
    QI_EQ_INT(b[i] + b[j], 6);

    int c[] = {1, 2, 3};
    QI_EQ_INT(two_sum_hash(c, 3, 100, &i, &j), 0);
    QI_EQ_INT(two_sum_brute(c, 3, 100, &i, &j), 0);

    int d[] = {-1, -2, -3, -4, -5};
    QI_EQ_INT(two_sum_hash(d, 5, -8, &i, &j), 1);
    QI_EQ_INT(d[i] + d[j], -8);
    return qi_report("35_two_sum");
}

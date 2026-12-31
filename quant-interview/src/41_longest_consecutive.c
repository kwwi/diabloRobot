/*
 * 41 最长连续序列
 * 暴力：排序后扫描。
 * 优化：哈希集合，只从序列起点向右延伸，均摊 O(n)。
 */
#include "qi_test.h"
#include <stdlib.h>

static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

static int longest_sort(const int *a, int n) {
    if (n == 0) return 0;
    int tmp[256];
    for (int i = 0; i < n; i++) tmp[i] = a[i];
    qsort(tmp, (size_t)n, sizeof(int), cmp_int);
    int best = 1, cur = 1;
    for (int i = 1; i < n; i++) {
        if (tmp[i] == tmp[i - 1]) continue;
        if (tmp[i] == tmp[i - 1] + 1) cur++;
        else cur = 1;
        if (cur > best) best = cur;
    }
    return best;
}

#define HSIZE 1024

static int longest_hash(const int *a, int n) {
    int key[HSIZE];
    char used[HSIZE];
    for (int i = 0; i < HSIZE; i++) used[i] = 0;
    for (int i = 0; i < n; i++) {
        unsigned h = (unsigned)a[i] * 2654435761u;
        for (int k = 0; k < HSIZE; k++) {
            int p = (int)((h + (unsigned)k) % HSIZE);
            if (!used[p]) {
                used[p] = 1;
                key[p] = a[i];
                break;
            }
            if (key[p] == a[i]) break;
        }
    }
    int best = 0;
    for (int i = 0; i < HSIZE; i++) {
        if (!used[i]) continue;
        int x = key[i];
        /* 是否存在 x-1 */
        int has_prev = 0;
        unsigned h = (unsigned)(x - 1) * 2654435761u;
        for (int k = 0; k < HSIZE; k++) {
            int p = (int)((h + (unsigned)k) % HSIZE);
            if (!used[p]) break;
            if (key[p] == x - 1) {
                has_prev = 1;
                break;
            }
        }
        if (has_prev) continue;
        int len = 1;
        int y = x + 1;
        for (;;) {
            int found = 0;
            h = (unsigned)y * 2654435761u;
            for (int k = 0; k < HSIZE; k++) {
                int p = (int)((h + (unsigned)k) % HSIZE);
                if (!used[p]) break;
                if (key[p] == y) {
                    found = 1;
                    break;
                }
            }
            if (!found) break;
            len++;
            y++;
        }
        if (len > best) best = len;
    }
    return best;
}

int main(void) {
    int a[] = {100, 4, 200, 1, 3, 2};
    QI_EQ_INT(longest_sort(a, 6), 4);
    QI_EQ_INT(longest_hash(a, 6), 4);

    int b[] = {0, 3, 7, 2, 5, 8, 4, 6, 0, 1};
    QI_EQ_INT(longest_sort(b, 10), 9);
    QI_EQ_INT(longest_hash(b, 10), 9);

    QI_EQ_INT(longest_hash(a, 0), 0);
    int c[] = {1};
    QI_EQ_INT(longest_hash(c, 1), 1);

    int d[] = {1, 2, 0, 1};
    QI_EQ_INT(longest_sort(d, 4), longest_hash(d, 4));
    return qi_report("41_longest_consecutive");
}

/*
 * 36 三数之和为 0
 * 暴力：三重循环 O(n^3)。
 * 优化：排序后固定一个数，双指针 O(n^2)，并跳过重复。
 */
#include "qi_test.h"
#include <stdlib.h>

static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

typedef struct {
    int a, b, c;
} Triple;

static int three_brute(int *nums, int n, Triple *out) {
    int tmp[64];
    for (int i = 0; i < n; i++) tmp[i] = nums[i];
    qsort(tmp, (size_t)n, sizeof(int), cmp_int);
    int m = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                if (tmp[i] + tmp[j] + tmp[k] == 0) {
                    int dup = 0;
                    for (int t = 0; t < m; t++)
                        if (out[t].a == tmp[i] && out[t].b == tmp[j] && out[t].c == tmp[k]) dup = 1;
                    if (!dup) out[m++] = (Triple){tmp[i], tmp[j], tmp[k]};
                }
            }
        }
    }
    return m;
}

static int three_fast(int *nums, int n, Triple *out) {
    int a[64];
    for (int i = 0; i < n; i++) a[i] = nums[i];
    qsort(a, (size_t)n, sizeof(int), cmp_int);
    int m = 0;
    for (int i = 0; i < n; i++) {
        if (i > 0 && a[i] == a[i - 1]) continue;
        int l = i + 1, r = n - 1;
        while (l < r) {
            int s = a[i] + a[l] + a[r];
            if (s < 0) l++;
            else if (s > 0) r--;
            else {
                out[m++] = (Triple){a[i], a[l], a[r]};
                int lv = a[l], rv = a[r];
                while (l < r && a[l] == lv) l++;
                while (l < r && a[r] == rv) r--;
            }
        }
    }
    return m;
}

static int same_set(Triple *a, int na, Triple *b, int nb) {
    if (na != nb) return 0;
    for (int i = 0; i < na; i++) {
        int found = 0;
        for (int j = 0; j < nb; j++)
            if (a[i].a == b[j].a && a[i].b == b[j].b && a[i].c == b[j].c) found = 1;
        if (!found) return 0;
    }
    return 1;
}

int main(void) {
    int a[] = {-1, 0, 1, 2, -1, -4};
    Triple x[16], y[16];
    int nx = three_brute(a, 6, x);
    int ny = three_fast(a, 6, y);
    QI_EQ_INT(nx, 2);
    QI_CHECK(same_set(x, nx, y, ny));

    int b[] = {0, 0, 0, 0};
    QI_EQ_INT(three_fast(b, 4, y), 1);
    QI_EQ_INT(y[0].a, 0);

    int c[] = {1, 2, 3};
    QI_EQ_INT(three_fast(c, 3, y), 0);

    int d[] = {0, 0, 0};
    QI_EQ_INT(three_brute(d, 3, x), three_fast(d, 3, y));
    return qi_report("36_three_sum");
}

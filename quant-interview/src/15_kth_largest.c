/*
 * 15 数组中的第 K 大元素
 * 暴力：全排序 O(n log n)。
 * 优化 1：大小为 K 的小根堆 O(n log K)。
 * 优化 2：快速选择，平均 O(n)。
 */
#include "qi_test.h"
#include <stdlib.h>

static int cmp_desc(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (y > x) - (y < x);
}

static int kth_sort(int *a, int n, int k) {
    int tmp[256];
    for (int i = 0; i < n; i++) tmp[i] = a[i];
    qsort(tmp, (size_t)n, sizeof(int), cmp_desc);
    return tmp[k - 1];
}

static void sift_up_min(int *h, int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p] <= h[i]) break;
        int t = h[p];
        h[p] = h[i];
        h[i] = t;
        i = p;
    }
}

static void sift_down_min(int *h, int n, int i) {
    for (;;) {
        int l = 2 * i + 1, r = l + 1, b = i;
        if (l < n && h[l] < h[b]) b = l;
        if (r < n && h[r] < h[b]) b = r;
        if (b == i) break;
        int t = h[b];
        h[b] = h[i];
        h[i] = t;
        i = b;
    }
}

static int kth_heap(const int *a, int n, int k) {
    int h[256];
    int hn = 0;
    for (int i = 0; i < n; i++) {
        if (hn < k) {
            h[hn] = a[i];
            sift_up_min(h, hn);
            hn++;
        } else if (a[i] > h[0]) {
            h[0] = a[i];
            sift_down_min(h, hn, 0);
        }
    }
    return h[0];
}

static void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

static int partition(int *a, int l, int r) {
    int pivot = a[r];
    int i = l;
    for (int j = l; j < r; j++) {
        if (a[j] > pivot) { /* 降序：大的放左边，第 k 大在下标 k-1 */
            swap(&a[i], &a[j]);
            i++;
        }
    }
    swap(&a[i], &a[r]);
    return i;
}

static int quickselect(int *a, int l, int r, int idx) {
    for (;;) {
        int p = partition(a, l, r);
        if (p == idx) return a[p];
        if (p < idx) l = p + 1;
        else r = p - 1;
    }
}

static int kth_qselect(int *a, int n, int k) {
    int tmp[256];
    for (int i = 0; i < n; i++) tmp[i] = a[i];
    return quickselect(tmp, 0, n - 1, k - 1);
}

int main(void) {
    int a[] = {3, 2, 1, 5, 6, 4};
    QI_EQ_INT(kth_sort(a, 6, 2), 5);
    QI_EQ_INT(kth_heap(a, 6, 2), 5);
    QI_EQ_INT(kth_qselect(a, 6, 2), 5);

    int b[] = {3, 2, 3, 1, 2, 4, 5, 5, 6};
    QI_EQ_INT(kth_heap(b, 9, 4), 4);
    QI_EQ_INT(kth_qselect(b, 9, 4), 4);

    QI_EQ_INT(kth_qselect(a, 6, 1), 6);
    QI_EQ_INT(kth_qselect(a, 6, 6), 1);

    unsigned seed = 21;
    for (int t = 0; t < 30; t++) {
        int x[40];
        for (int i = 0; i < 40; i++) {
            seed = seed * 1664525u + 1013904223u;
            x[i] = (int)(seed % 100) - 50;
        }
        int k = 1 + (int)(seed % 40);
        int s = kth_sort(x, 40, k);
        QI_EQ_INT(kth_heap(x, 40, k), s);
        QI_EQ_INT(kth_qselect(x, 40, k), s);
    }
    return qi_report("15_kth_largest");
}

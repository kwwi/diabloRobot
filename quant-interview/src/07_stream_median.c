/*
 * 07 数据流中位数
 * 暴力：每次插入后排序。
 * 优化：大根堆存较小一半，小根堆存较大一半，插入 O(log n)，查询 O(1)。
 */
#include "qi_test.h"
#include <stdlib.h>
#include <string.h>

static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

typedef struct {
    int data[1024];
    int n;
} BruteMedian;

static void bm_add(BruteMedian *m, int x) { m->data[m->n++] = x; }

static double bm_get(BruteMedian *m) {
    int tmp[1024];
    memcpy(tmp, m->data, sizeof(int) * (size_t)m->n);
    qsort(tmp, (size_t)m->n, sizeof(int), cmp_int);
    if (m->n % 2) return tmp[m->n / 2];
    return (tmp[m->n / 2 - 1] + tmp[m->n / 2]) / 2.0;
}

/* 堆：less=1 表示小根堆，less=0 大根堆 */
typedef struct {
    int a[1024];
    int n;
    int minheap;
} Heap;

static int heap_better(Heap *h, int x, int y) {
    return h->minheap ? (x < y) : (x > y);
}

static void heap_swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

static void heap_push(Heap *h, int x) {
    int i = h->n++;
    h->a[i] = x;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (!heap_better(h, h->a[i], h->a[p])) break;
        heap_swap(&h->a[i], &h->a[p]);
        i = p;
    }
}

static int heap_pop(Heap *h) {
    int ret = h->a[0];
    h->a[0] = h->a[--h->n];
    int i = 0;
    for (;;) {
        int l = 2 * i + 1, r = l + 1, b = i;
        if (l < h->n && heap_better(h, h->a[l], h->a[b])) b = l;
        if (r < h->n && heap_better(h, h->a[r], h->a[b])) b = r;
        if (b == i) break;
        heap_swap(&h->a[i], &h->a[b]);
        i = b;
    }
    return ret;
}

typedef struct {
    Heap lo; /* 大根堆，较小一半 */
    Heap hi; /* 小根堆，较大一半 */
} FastMedian;

static void fm_init(FastMedian *m) {
    m->lo.n = m->hi.n = 0;
    m->lo.minheap = 0;
    m->hi.minheap = 1;
}

static void fm_add(FastMedian *m, int x) {
    if (m->lo.n == 0 || x <= m->lo.a[0]) heap_push(&m->lo, x);
    else heap_push(&m->hi, x);
    /* 保持 lo 的数量等于 hi 或比 hi 多 1 */
    if (m->lo.n > m->hi.n + 1) heap_push(&m->hi, heap_pop(&m->lo));
    else if (m->hi.n > m->lo.n) heap_push(&m->lo, heap_pop(&m->hi));
}

static double fm_get(FastMedian *m) {
    if (m->lo.n > m->hi.n) return m->lo.a[0];
    return (m->lo.a[0] + m->hi.a[0]) / 2.0;
}

int main(void) {
    int stream[] = {5, 15, 1, 3, 8, 7, 9, 10, 20, 2};
    int n = 10;
    BruteMedian bm = {.n = 0};
    FastMedian fm;
    fm_init(&fm);
    for (int i = 0; i < n; i++) {
        bm_add(&bm, stream[i]);
        fm_add(&fm, stream[i]);
        QI_NEAR(bm_get(&bm), fm_get(&fm), 1e-12);
    }
    QI_NEAR(fm_get(&fm), 7.5, 1e-12); /* 排序后 1 2 3 5 7 8 9 10 15 20，中位 (7+8)/2 */

    FastMedian one;
    fm_init(&one);
    fm_add(&one, 42);
    QI_NEAR(fm_get(&one), 42, 0);

    unsigned seed = 7;
    BruteMedian bm2 = {.n = 0};
    FastMedian fm2;
    fm_init(&fm2);
    for (int i = 0; i < 80; i++) {
        seed = seed * 1664525u + 1013904223u;
        int x = (int)(seed % 1000) - 500;
        bm_add(&bm2, x);
        fm_add(&fm2, x);
        QI_NEAR(bm_get(&bm2), fm_get(&fm2), 1e-9);
    }
    return qi_report("07_stream_median");
}

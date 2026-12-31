/*
 * 17 合并 K 路有序行情流（按时间戳归并）
 * 暴力：每次扫描 K 路当前头，取最小。O(NK)。
 * 优化：小根堆维护 K 路当前头。O(N log K)。
 */
#include "qi_test.h"

typedef struct {
    int ts;
    int src;
    int val;
} Tick;

typedef struct {
    const Tick *a;
    int n;
    int i;
} Stream;

static int merge_brute(Stream *s, int k, Tick *out) {
    int n = 0;
    for (;;) {
        int best = -1;
        for (int i = 0; i < k; i++) {
            if (s[i].i >= s[i].n) continue;
            if (best < 0 || s[i].a[s[i].i].ts < s[best].a[s[best].i].ts ||
                (s[i].a[s[i].i].ts == s[best].a[s[best].i].ts && i < best))
                best = i;
        }
        if (best < 0) break;
        out[n++] = s[best].a[s[best].i++];
    }
    return n;
}

typedef struct {
    int ts;
    int src;
} HeapItem;

static void hi_swap(HeapItem *a, HeapItem *b) {
    HeapItem t = *a;
    *a = *b;
    *b = t;
}

static int hi_less(HeapItem a, HeapItem b) {
    if (a.ts != b.ts) return a.ts < b.ts;
    return a.src < b.src;
}

static void hi_up(HeapItem *h, int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (!hi_less(h[i], h[p])) break;
        hi_swap(&h[i], &h[p]);
        i = p;
    }
}

static void hi_down(HeapItem *h, int n, int i) {
    for (;;) {
        int l = 2 * i + 1, r = l + 1, b = i;
        if (l < n && hi_less(h[l], h[b])) b = l;
        if (r < n && hi_less(h[r], h[b])) b = r;
        if (b == i) break;
        hi_swap(&h[i], &h[b]);
        i = b;
    }
}

static int merge_heap(Stream *s, int k, Tick *out) {
    HeapItem h[32];
    int hn = 0;
    for (int i = 0; i < k; i++) {
        s[i].i = 0;
        if (s[i].n > 0) {
            h[hn] = (HeapItem){s[i].a[0].ts, i};
            hi_up(h, hn);
            hn++;
        }
    }
    int n = 0;
    while (hn) {
        HeapItem cur = h[0];
        h[0] = h[--hn];
        if (hn) hi_down(h, hn, 0);
        int src = cur.src;
        out[n++] = s[src].a[s[src].i++];
        if (s[src].i < s[src].n) {
            h[hn] = (HeapItem){s[src].a[s[src].i].ts, src};
            hi_up(h, hn);
            hn++;
        }
    }
    return n;
}

int main(void) {
    Tick a[] = {{1, 0, 10}, {4, 0, 11}, {7, 0, 12}};
    Tick b[] = {{2, 1, 20}, {4, 1, 21}, {8, 1, 22}};
    Tick c[] = {{3, 2, 30}, {5, 2, 31}};
    Stream s1[3] = {{a, 3, 0}, {b, 3, 0}, {c, 2, 0}};
    Stream s2[3] = {{a, 3, 0}, {b, 3, 0}, {c, 2, 0}};
    Tick o1[16], o2[16];
    int n1 = merge_brute(s1, 3, o1);
    int n2 = merge_heap(s2, 3, o2);
    QI_EQ_INT(n1, 8);
    QI_EQ_INT(n2, 8);
    for (int i = 0; i < n1; i++) {
        QI_EQ_INT(o1[i].ts, o2[i].ts);
        QI_EQ_INT(o1[i].val, o2[i].val);
        if (i) QI_CHECK(o2[i].ts >= o2[i - 1].ts);
    }

    Stream empty[2] = {{a, 0, 0}, {b, 0, 0}};
    QI_EQ_INT(merge_heap(empty, 2, o2), 0);

    Stream one[1] = {{a, 3, 0}};
    QI_EQ_INT(merge_heap(one, 1, o2), 3);
    QI_EQ_INT(o2[2].val, 12);
    return qi_report("17_merge_k_streams");
}

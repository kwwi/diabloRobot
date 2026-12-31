/*
 * 16 前 K 个高频元素（例如最活跃的 K 个合约）
 * 暴力：统计后全排序。
 * 优化：哈希计数 + 大小为 K 的小根堆。
 */
#include "qi_test.h"
#include <stdlib.h>

typedef struct {
    int val;
    int freq;
} VF;

static int cmp_freq_desc(const void *a, const void *b) {
    const VF *x = a, *y = b;
    if (x->freq != y->freq) return y->freq - x->freq;
    return x->val - y->val;
}

static int count_unique(const int *a, int n, VF *out) {
    int m = 0;
    for (int i = 0; i < n; i++) {
        int found = -1;
        for (int j = 0; j < m; j++) if (out[j].val == a[i]) found = j;
        if (found >= 0) out[found].freq++;
        else {
            out[m].val = a[i];
            out[m].freq = 1;
            m++;
        }
    }
    return m;
}

static void topk_sort(const int *a, int n, int k, int *out) {
    VF vf[256];
    int m = count_unique(a, n, vf);
    qsort(vf, (size_t)m, sizeof(VF), cmp_freq_desc);
    for (int i = 0; i < k; i++) out[i] = vf[i].val;
}

static int worse(VF a, VF b) {
    /* 堆顶是当前 K 个里最差的：频率更低，或频率相同值更大 */
    if (a.freq != b.freq) return a.freq < b.freq;
    return a.val > b.val;
}

static void heap_up(VF *h, int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (!worse(h[i], h[p])) break;
        VF t = h[i];
        h[i] = h[p];
        h[p] = t;
        i = p;
    }
}

static void heap_down(VF *h, int n, int i) {
    for (;;) {
        int l = 2 * i + 1, r = l + 1, b = i;
        if (l < n && worse(h[l], h[b])) b = l;
        if (r < n && worse(h[r], h[b])) b = r;
        if (b == i) break;
        VF t = h[b];
        h[b] = h[i];
        h[i] = t;
        i = b;
    }
}

static void topk_heap(const int *a, int n, int k, int *out) {
    VF vf[256];
    int m = count_unique(a, n, vf);
    VF h[256];
    int hn = 0;
    for (int i = 0; i < m; i++) {
        if (hn < k) {
            h[hn] = vf[i];
            heap_up(h, hn);
            hn++;
        } else if (!worse(vf[i], h[0]) && (vf[i].freq != h[0].freq || vf[i].val != h[0].val)) {
            /* vf[i] 比堆顶更好 */
            int better = vf[i].freq > h[0].freq || (vf[i].freq == h[0].freq && vf[i].val < h[0].val);
            if (better) {
                h[0] = vf[i];
                heap_down(h, hn, 0);
            }
        }
    }
    qsort(h, (size_t)hn, sizeof(VF), cmp_freq_desc);
    for (int i = 0; i < k; i++) out[i] = h[i].val;
}

static int same_multiset_freq(const int *src, int n, const int *a, const int *b, int k) {
    /* 比较两个 topk 的频率序列是否一致（值在并列时可能不同，所以比频率） */
    VF vf[256];
    int m = count_unique(src, n, vf);
    int fa[32], fb[32];
    for (int i = 0; i < k; i++) {
        fa[i] = fb[i] = -1;
        for (int j = 0; j < m; j++) {
            if (vf[j].val == a[i]) fa[i] = vf[j].freq;
            if (vf[j].val == b[i]) fb[i] = vf[j].freq;
        }
    }
    /* 排序频率 */
    for (int i = 0; i < k; i++)
        for (int j = i + 1; j < k; j++) {
            if (fa[j] > fa[i]) {
                int t = fa[i];
                fa[i] = fa[j];
                fa[j] = t;
            }
            if (fb[j] > fb[i]) {
                int t = fb[i];
                fb[i] = fb[j];
                fb[j] = t;
            }
        }
    for (int i = 0; i < k; i++) if (fa[i] != fb[i]) return 0;
    return 1;
}

int main(void) {
    int a[] = {1, 1, 1, 2, 2, 3};
    int x[2], y[2];
    topk_sort(a, 6, 2, x);
    topk_heap(a, 6, 2, y);
    QI_EQ_INT(x[0], 1);
    QI_EQ_INT(x[1], 2);
    QI_CHECK(same_multiset_freq(a, 6, x, y, 2));
    QI_EQ_INT(y[0], 1);

    int b[] = {1};
    topk_heap(b, 1, 1, y);
    QI_EQ_INT(y[0], 1);

    int c[] = {4, 4, 5, 5, 6};
    topk_sort(c, 5, 2, x);
    topk_heap(c, 5, 2, y);
    QI_CHECK(same_multiset_freq(c, 5, x, y, 2));
    return qi_report("16_top_k_frequent");
}

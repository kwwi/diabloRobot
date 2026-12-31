/*
 * 27 按权重随机抽样（例如按成交量抽一笔成交）
 * 暴力：把下标按权重展开成数组再均匀抽（权重很大时不可用）。
 * 优化：前缀和 + 二分，O(log n) 一次抽样。
 */
#include "qi_test.h"

static unsigned rng_state = 1;
static unsigned rng_u32(void) {
    unsigned x = rng_state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rng_state = x;
    return x;
}
static int rng_int(int n) {
    unsigned un = (unsigned)n;
    unsigned thresh = (0u - un) % un;
    unsigned x;
    do {
        x = rng_u32();
    } while (x < thresh);
    return (int)(x % un);
}

static int pick_expand(const int *w, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) total += w[i];
    int r = rng_int(total);
    for (int i = 0; i < n; i++) {
        if (r < w[i]) return i;
        r -= w[i];
    }
    return n - 1;
}

typedef struct {
    int prefix[64];
    int n;
    int total;
} AliasReady; /* 这里只用前缀和，名字沿用 */

static void wr_build(AliasReady *a, const int *w, int n) {
    a->n = n;
    int s = 0;
    for (int i = 0; i < n; i++) {
        s += w[i];
        a->prefix[i] = s;
    }
    a->total = s;
}

static int wr_pick(const AliasReady *a) {
    int r = rng_int(a->total); /* 0 .. total-1，落在前缀区间 */
    int lo = 0, hi = a->n - 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (a->prefix[mid] > r) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

int main(void) {
    int w[] = {1, 3, 0, 6};
    AliasReady a;
    wr_build(&a, w, 4);
    QI_EQ_INT(a.total, 10);

    int freq_e[4] = {0}, freq_b[4] = {0};
    rng_state = 99;
    for (int t = 0; t < 10000; t++) freq_e[pick_expand(w, 4)]++;
    rng_state = 99;
    for (int t = 0; t < 10000; t++) freq_b[wr_pick(&a)]++;
    /* 同一 RNG 种子下，两种实现消耗随机数的方式不同，所以分别检查比例 */
    QI_EQ_INT(freq_e[2], 0);
    QI_EQ_INT(freq_b[2], 0);
    QI_CHECK(freq_b[0] > 700 && freq_b[0] < 1300);   /* ~1000 */
    QI_CHECK(freq_b[1] > 2500 && freq_b[1] < 3500);   /* ~3000 */
    QI_CHECK(freq_b[3] > 5400 && freq_b[3] < 6600);   /* ~6000 */

    /* 确定性：前缀二分边界 */
    rng_state = 1;
    int seen_ok = 1;
    for (int t = 0; t < 100; t++) {
        int i = wr_pick(&a);
        if (i < 0 || i >= 4 || w[i] == 0) seen_ok = 0;
    }
    QI_CHECK(seen_ok);
    return qi_report("27_weighted_random");
}

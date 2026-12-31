/*
 * 26 蓄水池抽样：从未知长度的流中等概率抽取 k 个样本
 * 暴力：先存下流全部元素再随机（流可能无法全部存储）。
 * 优化：前 k 个直接放入；第 i 个（1-based，i>k）以 k/i 概率替换池中随机一项。
 */
#include "qi_test.h"
#include <stdlib.h>

static unsigned rng_state = 1;
static unsigned rng_u32(void) {
    /* xorshift32：比 LCG 取模更均匀，适合抽样演示 */
    unsigned x = rng_state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rng_state = x;
    return x;
}

static int rng_int(int n) { /* [0, n)，拒绝采样去掉取模偏差 */
    unsigned un = (unsigned)n;
    unsigned thresh = (0u - un) % un; /* 丢弃过小的值，使剩余区间长度是 n 的倍数 */
    unsigned x;
    do {
        x = rng_u32();
    } while (x < thresh);
    return (int)(x % un);
}

static void reservoir(const int *stream, int n, int k, int *out) {
    for (int i = 0; i < k; i++) out[i] = stream[i];
    for (int i = k; i < n; i++) {
        int j = rng_int(i + 1); /* 0..i */
        if (j < k) out[j] = stream[i];
    }
}

int main(void) {
    int stream[100];
    for (int i = 0; i < 100; i++) stream[i] = i;
    int out[5];
    rng_state = 42;
    reservoir(stream, 100, 5, out);
    for (int i = 0; i < 5; i++) {
        QI_CHECK(out[i] >= 0 && out[i] < 100);
        for (int j = i + 1; j < 5; j++) QI_CHECK(out[i] != out[j]);
    }

    /* 频率：每个元素被抽中的次数应接近 trials * k / n */
    int freq[20] = {0};
    int small[20];
    for (int i = 0; i < 20; i++) small[i] = i;
    int trials = 8000;
    rng_state = 7;
    for (int t = 0; t < trials; t++) {
        int samp[3];
        reservoir(small, 20, 3, samp);
        for (int i = 0; i < 3; i++) freq[samp[i]]++;
    }
    double expect = trials * 3.0 / 20.0;
    for (int i = 0; i < 20; i++) {
        QI_CHECK(freq[i] > expect * 0.7 && freq[i] < expect * 1.3);
    }

    /* k == n 时就是全集 */
    int all[20];
    reservoir(small, 20, 20, all);
    int seen[20] = {0};
    for (int i = 0; i < 20; i++) seen[all[i]]++;
    for (int i = 0; i < 20; i++) QI_EQ_INT(seen[i], 1);
    return qi_report("26_reservoir_sampling");
}

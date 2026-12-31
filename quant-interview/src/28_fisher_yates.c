/*
 * 28 Fisher-Yates 洗牌
 * 错误做法：每个位置与任意位置交换，分布不均匀。
 * 正确：i 从 n-1 到 1，与 [0, i] 中均匀随机位置交换。每种排列等概率。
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

static void shuffle(int *a, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rng_int(i + 1);
        int t = a[i];
        a[i] = a[j];
        a[j] = t;
    }
}

int main(void) {
    int a[] = {0, 1, 2, 3, 4};
    rng_state = 3;
    shuffle(a, 5);
    int seen[5] = {0};
    for (int i = 0; i < 5; i++) {
        QI_CHECK(a[i] >= 0 && a[i] < 5);
        seen[a[i]]++;
    }
    for (int i = 0; i < 5; i++) QI_EQ_INT(seen[i], 1);

    /* n=3 共 6 种排列，统计应大致均匀 */
    int cnt[6] = {0};
    rng_state = 11;
    int trials = 12000;
    for (int t = 0; t < trials; t++) {
        int p[] = {0, 1, 2};
        shuffle(p, 3);
        int id = p[0] * 2 + (p[1] > p[2] ? 1 : 0); /* 粗编码，改用更稳的 */
        /* 排列编号：0,1,2 的 Lehmer 不够直观，直接映射 */
        if (p[0] == 0 && p[1] == 1) id = 0;
        else if (p[0] == 0 && p[1] == 2) id = 1;
        else if (p[0] == 1 && p[1] == 0) id = 2;
        else if (p[0] == 1 && p[1] == 2) id = 3;
        else if (p[0] == 2 && p[1] == 0) id = 4;
        else id = 5;
        cnt[id]++;
    }
    for (int i = 0; i < 6; i++) {
        QI_CHECK(cnt[i] > 1600 && cnt[i] < 2400); /* 期望 2000 */
    }

    int one[] = {9};
    shuffle(one, 1);
    QI_EQ_INT(one[0], 9);
    return qi_report("28_fisher_yates");
}

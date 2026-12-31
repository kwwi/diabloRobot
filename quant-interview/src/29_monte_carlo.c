/*
 * 29 蒙特卡洛：估计圆周率，以及估计 E[max(S,0)] 这类期望
 * 思路：独立抽样，样本均值收敛到期望。量化里常用于期权 payoff、路径依赖。
 */
#include "qi_test.h"
#include <math.h>
#include <stdlib.h>

static unsigned rng_state = 1;
static double rng_u01(void) {
    unsigned x = rng_state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rng_state = x;
    return (x >> 8) * (1.0 / 16777216.0);
}

static double mc_pi(int n) {
    int hit = 0;
    for (int i = 0; i < n; i++) {
        double x = rng_u01();
        double y = rng_u01();
        if (x * x + y * y <= 1.0) hit++;
    }
    return 4.0 * hit / n;
}

/* 估计 E[(X-K)+]，X ~ Uniform(0,1)，解析值 = ∫_K^1 (x-K) dx = (1-K)^2 / 2 */
static double mc_call(int n, double k) {
    double s = 0;
    for (int i = 0; i < n; i++) {
        double x = rng_u01();
        double payoff = x > k ? x - k : 0;
        s += payoff;
    }
    return s / n;
}

int main(void) {
    rng_state = 123;
    double pi = mc_pi(200000);
    QI_NEAR(pi, 3.1415926535, 0.02);

    rng_state = 321;
    double k = 0.3;
    double est = mc_call(200000, k);
    double exact = (1 - k) * (1 - k) / 2;
    QI_NEAR(est, exact, 0.01);

    /* 样本量为 0 的保护：函数本身要求 n>0，这里测 n=1 不崩溃 */
    rng_state = 1;
    double p1 = mc_pi(1);
    QI_CHECK(p1 == 0.0 || p1 == 4.0);
    return qi_report("29_monte_carlo");
}

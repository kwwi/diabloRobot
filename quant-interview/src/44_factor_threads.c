/*
 * 44 多线程计算股票因子（非凸面经：多线程计算股票因子）
 * 因子示例：每只股票收益率序列的均值与样本标准差。
 * 暴力：单线程逐只股票计算。
 * 优化：按股票切分到多个线程，互不写同一块结果。
 */
#include "qi_test.h"
#include <math.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

#define NSTK 64
#define NDAY 128
#define NTHREAD 4

static double px[NSTK][NDAY];
static double mean_s[NSTK], std_s[NSTK];
static double mean_p[NSTK], std_p[NSTK];

static void factor_one(int s, double *mean, double *sd) {
    double r[NDAY];
    int m = NDAY - 1;
    for (int t = 1; t < NDAY; t++) r[t - 1] = px[s][t] / px[s][t - 1] - 1.0;
    double sum = 0;
    for (int i = 0; i < m; i++) sum += r[i];
    double mu = sum / m;
    double var = 0;
    for (int i = 0; i < m; i++) {
        double d = r[i] - mu;
        var += d * d;
    }
    var /= (m - 1);
    *mean = mu;
    *sd = sqrt(var);
}

static void factor_serial(void) {
    for (int s = 0; s < NSTK; s++) factor_one(s, &mean_s[s], &std_s[s]);
}

typedef struct {
    int begin, end;
} Range;

static void *worker(void *arg) {
    Range *rg = arg;
    for (int s = rg->begin; s < rg->end; s++) factor_one(s, &mean_p[s], &std_p[s]);
    return NULL;
}

static void factor_parallel(void) {
    pthread_t th[NTHREAD];
    Range rg[NTHREAD];
    int chunk = (NSTK + NTHREAD - 1) / NTHREAD;
    for (int i = 0; i < NTHREAD; i++) {
        rg[i].begin = i * chunk;
        rg[i].end = rg[i].begin + chunk;
        if (rg[i].end > NSTK) rg[i].end = NSTK;
        pthread_create(&th[i], NULL, worker, &rg[i]);
    }
    for (int i = 0; i < NTHREAD; i++) pthread_join(th[i], NULL);
}

int main(void) {
    unsigned seed = 1;
    for (int s = 0; s < NSTK; s++) {
        px[s][0] = 100.0 + s;
        for (int t = 1; t < NDAY; t++) {
            seed = seed * 1664525u + 1013904223u;
            double shock = ((int)(seed % 200) - 100) / 10000.0;
            px[s][t] = px[s][t - 1] * (1.0 + shock);
        }
    }
    factor_serial();
    factor_parallel();
    for (int s = 0; s < NSTK; s++) {
        QI_NEAR(mean_s[s], mean_p[s], 1e-12);
        QI_NEAR(std_s[s], std_p[s], 1e-12);
        QI_CHECK(std_s[s] >= 0);
    }
    return qi_report("44_factor_threads");
}

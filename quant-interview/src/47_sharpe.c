/*
 * 47 夏普比率
 * Sharpe = (mean(r) - rf) / std(r)
 * 一次扫描算均值，再算样本标准差。注意样本方差除以 n-1。
 */
#include "qi_test.h"
#include <math.h>

static double sharpe(const double *r, int n, double rf) {
    if (n < 2) return 0;
    double sum = 0;
    for (int i = 0; i < n; i++) sum += r[i];
    double mu = sum / n;
    double var = 0;
    for (int i = 0; i < n; i++) {
        double d = r[i] - mu;
        var += d * d;
    }
    var /= (n - 1);
    if (var <= 0) return 0;
    return (mu - rf) / sqrt(var);
}

int main(void) {
    double r[] = {0.01, 0.02, -0.01, 0.03, 0.00};
    int n = 5;
    double mu = (0.01 + 0.02 - 0.01 + 0.03 + 0.00) / 5;
    double var = 0;
    for (int i = 0; i < n; i++) var += (r[i] - mu) * (r[i] - mu);
    var /= 4;
    double expect = mu / sqrt(var);
    QI_NEAR(sharpe(r, n, 0), expect, 1e-12);

    double flat[] = {0.01, 0.01, 0.01};
    QI_NEAR(sharpe(flat, 3, 0), 0, 0);

    QI_NEAR(sharpe(r, 1, 0), 0, 0);

    double rf = 0.005;
    QI_NEAR(sharpe(r, n, rf), (mu - rf) / sqrt(var), 1e-12);
    return qi_report("47_sharpe");
}

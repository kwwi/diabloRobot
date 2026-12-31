/*
 * 03 VWAP（成交量加权平均价）
 * 暴力：每次询问重新扫描区间。
 * 优化：前缀和，区间 VWAP = (Σ p*q) / (Σ q)，询问 O(1)。
 */
#include "qi_test.h"

static double vwap_brute(const double *px, const double *qty, int l, int r) {
    double pq = 0, q = 0;
    for (int i = l; i <= r; i++) {
        pq += px[i] * qty[i];
        q += qty[i];
    }
    return q == 0 ? 0 : pq / q;
}

typedef struct {
    double pq[1024];
    double q[1024];
    int n;
} VwapPrefix;

static void vwap_build(VwapPrefix *vp, const double *px, const double *qty, int n) {
    vp->n = n;
    vp->pq[0] = 0;
    vp->q[0] = 0;
    for (int i = 0; i < n; i++) {
        vp->pq[i + 1] = vp->pq[i] + px[i] * qty[i];
        vp->q[i + 1] = vp->q[i] + qty[i];
    }
}

static double vwap_query(const VwapPrefix *vp, int l, int r) {
    double q = vp->q[r + 1] - vp->q[l];
    if (q == 0) return 0;
    return (vp->pq[r + 1] - vp->pq[l]) / q;
}

int main(void) {
    double px[] = {10.0, 10.2, 10.1, 10.4, 10.3};
    double qty[] = {100, 200, 50, 150, 80};
    int n = 5;
    VwapPrefix vp;
    vwap_build(&vp, px, qty, n);
    for (int l = 0; l < n; l++) {
        for (int r = l; r < n; r++) {
            QI_NEAR(vwap_brute(px, qty, l, r), vwap_query(&vp, l, r), 1e-12);
        }
    }
    /* 全样本手算 */
    double expect = (10.0 * 100 + 10.2 * 200 + 10.1 * 50 + 10.4 * 150 + 10.3 * 80) /
                    (100 + 200 + 50 + 150 + 80);
    QI_NEAR(vwap_query(&vp, 0, n - 1), expect, 1e-12);

    double zq[] = {0, 0, 0};
    double zp[] = {1, 2, 3};
    vwap_build(&vp, zp, zq, 3);
    QI_NEAR(vwap_query(&vp, 0, 2), 0, 0);
    return qi_report("03_vwap");
}

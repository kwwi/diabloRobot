/*
 * 34 高斯消元解线性方程组 Ax = b
 * 量化里出现在最小二乘正规方程、组合权重。
 * 实现部分主元消去，提高数值稳定性。
 */
#include "qi_test.h"
#include <math.h>
#include <string.h>

/* A 为 n x n，按行存储。成功返回 1，奇异返回 0。x 写出解。 */
static int gauss(double *A, double *b, int n, double *x) {
    double M[8][9];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) M[i][j] = A[i * n + j];
        M[i][n] = b[i];
    }
    for (int col = 0; col < n; col++) {
        int piv = col;
        for (int r = col + 1; r < n; r++)
            if (fabs(M[r][col]) > fabs(M[piv][col])) piv = r;
        if (fabs(M[piv][col]) < 1e-14) return 0;
        if (piv != col) {
            for (int j = col; j <= n; j++) {
                double t = M[col][j];
                M[col][j] = M[piv][j];
                M[piv][j] = t;
            }
        }
        for (int r = col + 1; r < n; r++) {
            double f = M[r][col] / M[col][col];
            for (int j = col; j <= n; j++) M[r][j] -= f * M[col][j];
        }
    }
    for (int i = n - 1; i >= 0; i--) {
        double s = M[i][n];
        for (int j = i + 1; j < n; j++) s -= M[i][j] * x[j];
        x[i] = s / M[i][i];
    }
    return 1;
}

static void matvec(const double *A, const double *x, int n, double *y) {
    for (int i = 0; i < n; i++) {
        y[i] = 0;
        for (int j = 0; j < n; j++) y[i] += A[i * n + j] * x[j];
    }
}

int main(void) {
    /* 2x + y = 5; x + 3y = 6 => x=1.8?  wait: 2*1.8 + 0.8 = 4.4 不对
       2x+y=5, x+3y=5 => x=2, y=1 */
    double A[] = {2, 1, 1, 3};
    double b[] = {5, 5};
    double x[2];
    QI_EQ_INT(gauss(A, b, 2, x), 1);
    QI_NEAR(x[0], 2.0, 1e-12);
    QI_NEAR(x[1], 1.0, 1e-12);

    double A3[] = {1, 1, 1, 0, 2, 5, 2, 5, -1};
    double b3[] = {6, -4, 27};
    double x3[3], y3[3];
    QI_EQ_INT(gauss(A3, b3, 3, x3), 1);
    matvec(A3, x3, 3, y3);
    for (int i = 0; i < 3; i++) QI_NEAR(y3[i], b3[i], 1e-9);

    double S[] = {1, 2, 2, 4}; /* 奇异 */
    double bs[] = {1, 2};
    QI_EQ_INT(gauss(S, bs, 2, x), 0);

    /* 需要换主元：第一列第一个元素为 0 */
    double P[] = {0, 1, 1, 0};
    double bp[] = {3, 4};
    QI_EQ_INT(gauss(P, bp, 2, x), 1);
    QI_NEAR(x[0], 4, 1e-12);
    QI_NEAR(x[1], 3, 1e-12);
    return qi_report("34_gaussian");
}

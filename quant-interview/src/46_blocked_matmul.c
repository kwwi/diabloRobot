/*
 * 46 矩阵乘法与分块（非凸相关面经提到 cache 友好的分块乘法）
 * 暴力：三重循环 ijk，内层跳跃访问 B 的列，缓存不友好。
 * 优化：改成 ikj 提高空间局部性；再按块计算，让工作集落在缓存里。
 * 正确性与朴素实现对照。
 */
#include "qi_test.h"
#include <string.h>

#define N 64
#define BS 16

static void matmul_ijk(const double A[N][N], const double B[N][N], double C[N][N]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            double s = 0;
            for (int k = 0; k < N; k++) s += A[i][k] * B[k][j];
            C[i][j] = s;
        }
}

static void matmul_ikj(const double A[N][N], const double B[N][N], double C[N][N]) {
    memset(C, 0, sizeof(double) * N * N);
    for (int i = 0; i < N; i++)
        for (int k = 0; k < N; k++) {
            double aik = A[i][k];
            for (int j = 0; j < N; j++) C[i][j] += aik * B[k][j];
        }
}

static void matmul_block(const double A[N][N], const double B[N][N], double C[N][N]) {
    memset(C, 0, sizeof(double) * N * N);
    for (int ii = 0; ii < N; ii += BS)
        for (int kk = 0; kk < N; kk += BS)
            for (int jj = 0; jj < N; jj += BS)
                for (int i = ii; i < ii + BS; i++)
                    for (int k = kk; k < kk + BS; k++) {
                        double aik = A[i][k];
                        for (int j = jj; j < jj + BS; j++) C[i][j] += aik * B[k][j];
                    }
}

int main(void) {
    static double A[N][N], B[N][N], C1[N][N], C2[N][N], C3[N][N];
    unsigned seed = 4;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            seed = seed * 1103515245u + 12345u;
            A[i][j] = ((int)(seed % 100) - 50) / 10.0;
            seed = seed * 1103515245u + 12345u;
            B[i][j] = ((int)(seed % 100) - 50) / 10.0;
        }
    matmul_ijk(A, B, C1);
    matmul_ikj(A, B, C2);
    matmul_block(A, B, C3);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            QI_NEAR(C1[i][j], C2[i][j], 1e-9);
            QI_NEAR(C1[i][j], C3[i][j], 1e-9);
        }

    /* 单位阵 */
    memset(A, 0, sizeof(A));
    for (int i = 0; i < N; i++) A[i][i] = 1;
    matmul_block(A, B, C3);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) QI_NEAR(C3[i][j], B[i][j], 0);
    return qi_report("46_blocked_matmul");
}

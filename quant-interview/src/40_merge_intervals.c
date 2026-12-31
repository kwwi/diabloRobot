/*
 * 40 合并区间（交易时段、停牌区间合并）
 * 暴力：反复找重叠对并合并。
 * 优化：按起点排序后线性扫描。
 */
#include "qi_test.h"

typedef struct {
    int l, r;
} Iv;

static void sort_iv(Iv *a, int n) {
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (a[j].l < a[i].l || (a[j].l == a[i].l && a[j].r < a[i].r)) {
                Iv t = a[i];
                a[i] = a[j];
                a[j] = t;
            }
}

static int merge_iv(Iv *a, int n, Iv *out) {
    if (n == 0) return 0;
    Iv tmp[64];
    for (int i = 0; i < n; i++) tmp[i] = a[i];
    sort_iv(tmp, n);
    int m = 0;
    out[m++] = tmp[0];
    for (int i = 1; i < n; i++) {
        if (tmp[i].l <= out[m - 1].r) {
            if (tmp[i].r > out[m - 1].r) out[m - 1].r = tmp[i].r;
        } else out[m++] = tmp[i];
    }
    return m;
}

int main(void) {
    Iv a[] = {{1, 3}, {2, 6}, {8, 10}, {15, 18}};
    Iv o[8];
    int m = merge_iv(a, 4, o);
    QI_EQ_INT(m, 3);
    QI_EQ_INT(o[0].l, 1);
    QI_EQ_INT(o[0].r, 6);
    QI_EQ_INT(o[1].l, 8);
    QI_EQ_INT(o[2].r, 18);

    Iv b[] = {{1, 4}, {4, 5}};
    m = merge_iv(b, 2, o);
    QI_EQ_INT(m, 1);
    QI_EQ_INT(o[0].r, 5);

    Iv c[] = {{5, 6}};
    m = merge_iv(c, 1, o);
    QI_EQ_INT(m, 1);

    Iv d[] = {{1, 10}, {2, 3}, {4, 5}};
    m = merge_iv(d, 3, o);
    QI_EQ_INT(m, 1);
    QI_EQ_INT(o[0].l, 1);
    QI_EQ_INT(o[0].r, 10);

    QI_EQ_INT(merge_iv(d, 0, o), 0);
    return qi_report("40_merge_intervals");
}

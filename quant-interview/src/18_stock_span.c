/*
 * 18 股票价格跨度 / 下一个更大元素
 * span[i] = 连续多少天价格 <= 今天（含今天）。
 * 暴力：每天向左扫描。
 * 优化：单调递减栈，均摊 O(n)。
 */
#include "qi_test.h"

static void span_brute(const int *p, int n, int *out) {
    for (int i = 0; i < n; i++) {
        int s = 1;
        for (int j = i - 1; j >= 0 && p[j] <= p[i]; j--) s++;
        out[i] = s;
    }
}

static void span_stack(const int *p, int n, int *out) {
    int st[1024];
    int top = 0;
    for (int i = 0; i < n; i++) {
        while (top > 0 && p[st[top - 1]] <= p[i]) top--;
        out[i] = top == 0 ? i + 1 : i - st[top - 1];
        st[top++] = i;
    }
}

/* 下一个更大元素：右边第一个严格更大的价格，没有则为 -1 */
static void nge_brute(const int *p, int n, int *out) {
    for (int i = 0; i < n; i++) {
        out[i] = -1;
        for (int j = i + 1; j < n; j++) {
            if (p[j] > p[i]) {
                out[i] = p[j];
                break;
            }
        }
    }
}

static void nge_stack(const int *p, int n, int *out) {
    int st[1024];
    int top = 0;
    for (int i = 0; i < n; i++) out[i] = -1;
    for (int i = 0; i < n; i++) {
        while (top > 0 && p[st[top - 1]] < p[i]) {
            out[st[top - 1]] = p[i];
            top--;
        }
        st[top++] = i;
    }
}

int main(void) {
    int p[] = {100, 80, 60, 70, 60, 75, 85};
    int a[7], b[7];
    span_brute(p, 7, a);
    span_stack(p, 7, b);
    int expect[] = {1, 1, 1, 2, 1, 4, 6};
    for (int i = 0; i < 7; i++) {
        QI_EQ_INT(a[i], b[i]);
        QI_EQ_INT(b[i], expect[i]);
    }

    nge_brute(p, 7, a);
    nge_stack(p, 7, b);
    for (int i = 0; i < 7; i++) QI_EQ_INT(a[i], b[i]);
    QI_EQ_INT(b[0], -1);
    QI_EQ_INT(b[1], 85);

    int up[] = {1, 2, 3};
    span_stack(up, 3, b);
    QI_EQ_INT(b[0], 1);
    QI_EQ_INT(b[1], 2);
    QI_EQ_INT(b[2], 3);
    return qi_report("18_stock_span");
}

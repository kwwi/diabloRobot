/*
 * 02 集合竞价出清价格
 * 给定买卖限价单，找使成交量最大的价格；成交量相同取更接近参考价者。
 *
 * 暴力：枚举所有出现过的价格，对每个价格重新扫描全部订单。
 * 优化：价格排序后，用前缀买量 / 后缀卖量，一次扫描得到每个候选价的可成交量。
 */
#include "qi_test.h"
#include <stdlib.h>
#include <string.h>

typedef struct {
    int price;
    int qty;
    int is_buy;
} AO;

static int cmp_int(const void *a, const void *b) {
    return *(const int *)a - *(const int *)b;
}

/* 返回出清价；若无法成交返回 -1。volume 写出最大成交量。 */
static int auction_brute(const AO *o, int n, int ref, int *volume) {
    int prices[256];
    int np = 0;
    for (int i = 0; i < n; i++) {
        int seen = 0;
        for (int j = 0; j < np; j++) if (prices[j] == o[i].price) seen = 1;
        if (!seen) prices[np++] = o[i].price;
    }
    int best_p = -1, best_v = 0, best_diff = 0;
    for (int k = 0; k < np; k++) {
        int p = prices[k];
        int buy = 0, sell = 0;
        for (int i = 0; i < n; i++) {
            if (o[i].is_buy && o[i].price >= p) buy += o[i].qty;
            if (!o[i].is_buy && o[i].price <= p) sell += o[i].qty;
        }
        int v = buy < sell ? buy : sell;
        int diff = p > ref ? p - ref : ref - p;
        if (v > best_v || (v == best_v && v > 0 && (best_p < 0 || diff < best_diff ||
                                                    (diff == best_diff && p < best_p)))) {
            best_v = v;
            best_p = p;
            best_diff = diff;
        }
    }
    *volume = best_v;
    return best_v > 0 ? best_p : -1;
}

static int auction_fast(const AO *o, int n, int ref, int *volume) {
    int prices[256];
    int np = 0;
    for (int i = 0; i < n; i++) prices[np++] = o[i].price;
    qsort(prices, (size_t)np, sizeof(int), cmp_int);
    int m = 0;
    for (int i = 0; i < np; i++) {
        if (i == 0 || prices[i] != prices[i - 1]) prices[m++] = prices[i];
    }
    np = m;

    /* buy_ge[k] = 价格 >= prices[k] 的买量；sell_le[k] = 价格 <= prices[k] 的卖量 */
    int buy_ge[256] = {0};
    int sell_le[256] = {0};
    for (int i = 0; i < n; i++) {
        /* 找到价格下标 */
        int lo = 0, hi = np;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (prices[mid] < o[i].price) lo = mid + 1;
            else hi = mid;
        }
        int idx = lo;
        if (o[i].is_buy) {
            /* 该买单对所有 p <= order.price 都计入，即下标 0..idx */
            for (int k = 0; k <= idx; k++) buy_ge[k] += o[i].qty;
        } else {
            for (int k = idx; k < np; k++) sell_le[k] += o[i].qty;
        }
    }

    int best_p = -1, best_v = 0, best_diff = 0;
    for (int k = 0; k < np; k++) {
        int v = buy_ge[k] < sell_le[k] ? buy_ge[k] : sell_le[k];
        int p = prices[k];
        int diff = p > ref ? p - ref : ref - p;
        if (v > best_v || (v == best_v && v > 0 && (best_p < 0 || diff < best_diff ||
                                                    (diff == best_diff && p < best_p)))) {
            best_v = v;
            best_p = p;
            best_diff = diff;
        }
    }
    *volume = best_v;
    return best_v > 0 ? best_p : -1;
}

/* 真正的线性优化：排序后前缀累加，避免对每个订单扫一遍价格。 */
static int auction_optimal(const AO *o, int n, int ref, int *volume) {
    AO a[256];
    memcpy(a, o, sizeof(AO) * (size_t)n);
    /* 按价格排序订单 */
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[j].price < a[i].price) {
                AO t = a[i];
                a[i] = a[j];
                a[j] = t;
            }
        }
    }
    int prices[256], np = 0;
    for (int i = 0; i < n; i++) {
        if (np == 0 || a[i].price != prices[np - 1]) prices[np++] = a[i].price;
    }
    int buy_at[256] = {0}, sell_at[256] = {0};
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = np;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (prices[mid] < a[i].price) lo = mid + 1;
            else hi = mid;
        }
        if (a[i].is_buy) buy_at[lo] += a[i].qty;
        else sell_at[lo] += a[i].qty;
    }
    int buy_ge[256], sell_le[256];
    int acc = 0;
    for (int k = np - 1; k >= 0; k--) {
        acc += buy_at[k];
        buy_ge[k] = acc;
    }
    acc = 0;
    for (int k = 0; k < np; k++) {
        acc += sell_at[k];
        sell_le[k] = acc;
    }
    int best_p = -1, best_v = 0, best_diff = 0;
    for (int k = 0; k < np; k++) {
        int v = buy_ge[k] < sell_le[k] ? buy_ge[k] : sell_le[k];
        int p = prices[k];
        int diff = p > ref ? p - ref : ref - p;
        if (v > best_v || (v == best_v && v > 0 && (best_p < 0 || diff < best_diff ||
                                                    (diff == best_diff && p < best_p)))) {
            best_v = v;
            best_p = p;
            best_diff = diff;
        }
    }
    *volume = best_v;
    return best_v > 0 ? best_p : -1;
}

int main(void) {
    AO book[] = {
        {10, 5, 1}, {11, 3, 1}, {12, 4, 1},
        {9, 2, 0},  {10, 6, 0}, {11, 5, 0},
    };
    int n = (int)(sizeof(book) / sizeof(book[0]));
    int vb, vf, vo;
    int pb = auction_brute(book, n, 10, &vb);
    int pf = auction_fast(book, n, 10, &vf);
    int po = auction_optimal(book, n, 10, &vo);
    QI_EQ_INT(pb, pf);
    QI_EQ_INT(pb, po);
    QI_EQ_INT(vb, vf);
    QI_EQ_INT(vb, vo);
    QI_CHECK(vb > 0);

    AO none[] = {{10, 1, 1}, {12, 1, 0}};
    QI_EQ_INT(auction_optimal(none, 2, 10, &vo), -1);
    QI_EQ_INT(vo, 0);

    /* 随机对照 */
    unsigned seed = 1;
    for (int t = 0; t < 50; t++) {
        AO rnd[30];
        int m = 8 + (int)(seed % 10);
        for (int i = 0; i < m; i++) {
            seed = seed * 1103515245u + 12345u;
            rnd[i].price = 1 + (int)(seed % 20);
            seed = seed * 1103515245u + 12345u;
            rnd[i].qty = 1 + (int)(seed % 9);
            seed = seed * 1103515245u + 12345u;
            rnd[i].is_buy = (int)(seed % 2);
        }
        int p1 = auction_brute(rnd, m, 10, &vb);
        int p2 = auction_optimal(rnd, m, 10, &vo);
        QI_EQ_INT(p1, p2);
        QI_EQ_INT(vb, vo);
    }
    return qi_report("02_auction_clearing");
}

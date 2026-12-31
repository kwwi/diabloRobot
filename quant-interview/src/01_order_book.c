/*
 * 01 限价订单簿撮合（价格时间优先）
 *
 * 暴力：所有挂单放在无序数组里，每次撮合扫描全表找最优对手价。
 * 优化：买卖两侧各自维护价格档，档内 FIFO；订单 id 用哈希定位，撤单 O(1)。
 */
#include "qi_test.h"
#include <string.h>

#define MAX_ORDERS 4096
#define HASH_SIZE 8192
#define MAX_TRADES 4096

typedef enum { SIDE_BUY = 0, SIDE_SELL = 1 } Side;

typedef struct {
    int id;
    Side side;
    int price; /* ticks */
    int qty;
    int ts;
    int alive;
} Order;

typedef struct {
    int buy_id;
    int sell_id;
    int price;
    int qty;
} Trade;

/* ---------- 暴力实现：无序数组 ---------- */

typedef struct {
    Order orders[MAX_ORDERS];
    int n;
    int clock;
} BruteBook;

static void brute_init(BruteBook *b) {
    memset(b, 0, sizeof(*b));
}

static int brute_better(const Order *a, const Order *b, Side taker) {
    /* taker 买：更低卖价更好；taker 卖：更高买价更好。同价更早更好。 */
    if (taker == SIDE_BUY) {
        if (a->price != b->price) return a->price < b->price;
    } else {
        if (a->price != b->price) return a->price > b->price;
    }
    return a->ts < b->ts;
}

static int brute_cross(const Order *rest, Side taker_side, int taker_price, int is_market) {
    if (!rest->alive || rest->qty <= 0) return 0;
    if (taker_side == SIDE_BUY) {
        if (rest->side != SIDE_SELL) return 0;
        return is_market || rest->price <= taker_price;
    }
    if (rest->side != SIDE_BUY) return 0;
    return is_market || rest->price >= taker_price;
}

static int brute_add(BruteBook *b, int id, Side side, int price, int qty, int is_market,
                     Trade *trades, int *ntrades) {
    *ntrades = 0;
    int remain = qty;
    while (remain > 0) {
        int best = -1;
        for (int i = 0; i < b->n; i++) {
            if (!brute_cross(&b->orders[i], side, price, is_market)) continue;
            if (best < 0 || brute_better(&b->orders[i], &b->orders[best], side)) best = i;
        }
        if (best < 0) break;
        Order *r = &b->orders[best];
        int fill = remain < r->qty ? remain : r->qty;
        Trade t;
        t.buy_id = side == SIDE_BUY ? id : r->id;
        t.sell_id = side == SIDE_SELL ? id : r->id;
        t.price = r->price; /* 成交价取挂单价格 */
        t.qty = fill;
        trades[(*ntrades)++] = t;
        r->qty -= fill;
        remain -= fill;
        if (r->qty == 0) r->alive = 0;
    }
    if (!is_market && remain > 0) {
        Order o = {id, side, price, remain, ++b->clock, 1};
        b->orders[b->n++] = o;
    }
    return remain;
}

static int brute_cancel(BruteBook *b, int id) {
    for (int i = 0; i < b->n; i++) {
        if (b->orders[i].alive && b->orders[i].id == id) {
            b->orders[i].alive = 0;
            b->orders[i].qty = 0;
            return 1;
        }
    }
    return 0;
}

/* ---------- 优化实现：价格档 + FIFO + 哈希 ---------- */

typedef struct Node {
    int order_idx;
    struct Node *prev, *next;
} Node;

typedef struct {
    int price;
    Node *head, *tail;
    int total_qty;
} Level;

typedef struct {
    Order orders[MAX_ORDERS];
    int norders;
    int clock;
    int id_to_idx[HASH_SIZE]; /* -1 empty, -2 tombstone */
    Level bids[MAX_ORDERS];
    int nbids; /* 按价格降序 */
    Level asks[MAX_ORDERS];
    int nasks; /* 按价格升序 */
} FastBook;

static int hash_id(int id) {
    unsigned x = (unsigned)id * 2654435761u;
    return (int)(x % HASH_SIZE);
}

static void fast_init(FastBook *b) {
    memset(b, 0, sizeof(*b));
    for (int i = 0; i < HASH_SIZE; i++) b->id_to_idx[i] = -1;
}

static int fast_find_slot(FastBook *b, int id) {
    int h = hash_id(id);
    for (int k = 0; k < HASH_SIZE; k++) {
        int i = (h + k) % HASH_SIZE;
        if (b->id_to_idx[i] == -1) return -1;
        if (b->id_to_idx[i] >= 0 && b->orders[b->id_to_idx[i]].id == id)
            return b->id_to_idx[i];
    }
    return -1;
}

static void fast_hash_put(FastBook *b, int id, int idx) {
    int h = hash_id(id);
    for (int k = 0; k < HASH_SIZE; k++) {
        int i = (h + k) % HASH_SIZE;
        if (b->id_to_idx[i] < 0) {
            b->id_to_idx[i] = idx;
            return;
        }
    }
}

static void fast_hash_del(FastBook *b, int id) {
    int h = hash_id(id);
    for (int k = 0; k < HASH_SIZE; k++) {
        int i = (h + k) % HASH_SIZE;
        if (b->id_to_idx[i] == -1) return;
        if (b->id_to_idx[i] >= 0 && b->orders[b->id_to_idx[i]].id == id) {
            b->id_to_idx[i] = -2;
            return;
        }
    }
}

static int find_level(Level *lv, int n, int price, int desc) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (lv[mid].price == price) return mid;
        int go_left = desc ? (lv[mid].price > price) : (lv[mid].price < price);
        if (go_left) lo = mid + 1;
        else hi = mid;
    }
    return -1 - lo; /* 插入点编码 */
}

static int insert_level(Level *lv, int *n, int price, int desc) {
    int pos = find_level(lv, *n, price, desc);
    if (pos >= 0) return pos;
    pos = -1 - pos;
    memmove(&lv[pos + 1], &lv[pos], sizeof(Level) * (size_t)(*n - pos));
    lv[pos].price = price;
    lv[pos].head = lv[pos].tail = NULL;
    lv[pos].total_qty = 0;
    (*n)++;
    return pos;
}

static void level_push(Level *lv, Node *nd) {
    nd->prev = lv->tail;
    nd->next = NULL;
    if (lv->tail) lv->tail->next = nd;
    else lv->head = nd;
    lv->tail = nd;
}

static void level_erase(Level *lv, Node *nd) {
    if (nd->prev) nd->prev->next = nd->next;
    else lv->head = nd->next;
    if (nd->next) nd->next->prev = nd->prev;
    else lv->tail = nd->prev;
}

static Node nodes[MAX_ORDERS];

static void rest_order(FastBook *b, int idx) {
    Order *o = &b->orders[idx];
    Level *lv;
    int n;
    if (o->side == SIDE_BUY) {
        int p = insert_level(b->bids, &b->nbids, o->price, 1);
        lv = &b->bids[p];
        n = b->nbids;
        (void)n;
    } else {
        int p = insert_level(b->asks, &b->nasks, o->price, 0);
        lv = &b->asks[p];
    }
    nodes[idx].order_idx = idx;
    level_push(lv, &nodes[idx]);
    lv->total_qty += o->qty;
}

static void remove_empty_level(Level *lv, int *n, int pos) {
    if (lv[pos].head) return;
    memmove(&lv[pos], &lv[pos + 1], sizeof(Level) * (size_t)(*n - pos - 1));
    (*n)--;
}

static int fast_add(FastBook *b, int id, Side side, int price, int qty, int is_market,
                    Trade *trades, int *ntrades) {
    *ntrades = 0;
    int remain = qty;
    while (remain > 0) {
        Level *opp;
        int *nopp;
        if (side == SIDE_BUY) {
            if (b->nasks == 0) break;
            opp = b->asks;
            nopp = &b->nasks;
            if (!is_market && opp[0].price > price) break;
        } else {
            if (b->nbids == 0) break;
            opp = b->bids;
            nopp = &b->nbids;
            if (!is_market && opp[0].price < price) break;
        }
        Node *nd = opp[0].head;
        Order *r = &b->orders[nd->order_idx];
        int fill = remain < r->qty ? remain : r->qty;
        Trade t;
        t.buy_id = side == SIDE_BUY ? id : r->id;
        t.sell_id = side == SIDE_SELL ? id : r->id;
        t.price = r->price;
        t.qty = fill;
        trades[(*ntrades)++] = t;
        r->qty -= fill;
        remain -= fill;
        opp[0].total_qty -= fill;
        if (r->qty == 0) {
            r->alive = 0;
            level_erase(&opp[0], nd);
            fast_hash_del(b, r->id);
            remove_empty_level(opp, nopp, 0);
        }
    }
    if (!is_market && remain > 0) {
        int idx = b->norders++;
        b->orders[idx] = (Order){id, side, price, remain, ++b->clock, 1};
        fast_hash_put(b, id, idx);
        rest_order(b, idx);
    }
    return remain;
}

static int fast_cancel(FastBook *b, int id) {
    int idx = fast_find_slot(b, id);
    if (idx < 0 || !b->orders[idx].alive) return 0;
    Order *o = &b->orders[idx];
    Level *lv;
    int *n;
    int desc;
    if (o->side == SIDE_BUY) {
        lv = b->bids;
        n = &b->nbids;
        desc = 1;
    } else {
        lv = b->asks;
        n = &b->nasks;
        desc = 0;
    }
    int pos = find_level(lv, *n, o->price, desc);
    if (pos < 0) return 0;
    lv[pos].total_qty -= o->qty;
    level_erase(&lv[pos], &nodes[idx]);
    o->alive = 0;
    o->qty = 0;
    fast_hash_del(b, id);
    remove_empty_level(lv, n, pos);
    return 1;
}

static int trades_equal(Trade *a, int na, Trade *b, int nb) {
    if (na != nb) return 0;
    for (int i = 0; i < na; i++) {
        if (a[i].buy_id != b[i].buy_id || a[i].sell_id != b[i].sell_id ||
            a[i].price != b[i].price || a[i].qty != b[i].qty)
            return 0;
    }
    return 1;
}

static void run_script(void) {
    BruteBook bb;
    FastBook fb;
    brute_init(&bb);
    fast_init(&fb);
    Trade tb[MAX_TRADES], tf[MAX_TRADES];
    int nb, nf;

    struct {
        int id, side, px, qty, mkt, cancel;
    } ev[] = {
        {1, SIDE_SELL, 101, 10, 0, 0},
        {2, SIDE_SELL, 101, 5, 0, 0},
        {3, SIDE_SELL, 102, 8, 0, 0},
        {4, SIDE_BUY, 100, 7, 0, 0},
        {5, SIDE_BUY, 101, 12, 0, 0}, /* 吃掉 1 的 10 和 2 的 2 */
        {6, SIDE_BUY, 103, 20, 0, 0},
        {7, SIDE_SELL, 99, 4, 0, 0},
        {0, 0, 0, 0, 0, 4}, /* 撤掉未成交的买单 4 */
        {8, SIDE_SELL, 0, 6, 1, 0}, /* 市价卖 */
        {9, SIDE_BUY, 105, 3, 0, 0},
    };

    for (size_t i = 0; i < sizeof(ev) / sizeof(ev[0]); i++) {
        if (ev[i].cancel) {
            int cb = brute_cancel(&bb, ev[i].cancel);
            int cf = fast_cancel(&fb, ev[i].cancel);
            QI_EQ_INT(cb, cf);
            continue;
        }
        brute_add(&bb, ev[i].id, (Side)ev[i].side, ev[i].px, ev[i].qty, ev[i].mkt, tb, &nb);
        fast_add(&fb, ev[i].id, (Side)ev[i].side, ev[i].px, ev[i].qty, ev[i].mkt, tf, &nf);
        QI_CHECK(trades_equal(tb, nb, tf, nf));
    }

    /* 明确断言：第一笔交叉应吃掉卖单 1 的 10 手，价格 101 */
    brute_init(&bb);
    fast_init(&fb);
    brute_add(&bb, 1, SIDE_SELL, 101, 10, 0, tb, &nb);
    brute_add(&bb, 2, SIDE_SELL, 101, 5, 0, tb, &nb);
    brute_add(&bb, 5, SIDE_BUY, 101, 12, 0, tb, &nb);
    QI_EQ_INT(nb, 2);
    QI_EQ_INT(tb[0].sell_id, 1);
    QI_EQ_INT(tb[0].qty, 10);
    QI_EQ_INT(tb[0].price, 101);
    QI_EQ_INT(tb[1].sell_id, 2);
    QI_EQ_INT(tb[1].qty, 2);

    fast_add(&fb, 1, SIDE_SELL, 101, 10, 0, tf, &nf);
    fast_add(&fb, 2, SIDE_SELL, 101, 5, 0, tf, &nf);
    fast_add(&fb, 5, SIDE_BUY, 101, 12, 0, tf, &nf);
    QI_CHECK(trades_equal(tb, nb, tf, nf));
    QI_EQ_INT(fast_cancel(&fb, 2), 1);
    QI_EQ_INT(fast_cancel(&fb, 2), 0);
}

int main(void) {
    run_script();
    return qi_report("01_order_book");
}

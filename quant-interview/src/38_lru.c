/*
 * 38 LRU 缓存（最近最少使用；行情/订单热点缓存常考）
 * 暴力：数组记录时间戳，淘汰时扫描 O(n)。
 * 优化：哈希表 + 双向链表，get/put 都是 O(1)。
 */
#include "qi_test.h"
#include <string.h>

#define CAP 3
#define HSIZE 64

typedef struct {
    int key, val, stamp;
    int used;
} BruteEnt;

typedef struct {
    BruteEnt e[CAP];
    int clock;
} BruteLRU;

static void blru_init(BruteLRU *c) { memset(c, 0, sizeof(*c)); }

static int blru_get(BruteLRU *c, int key) {
    for (int i = 0; i < CAP; i++) {
        if (c->e[i].used && c->e[i].key == key) {
            c->e[i].stamp = ++c->clock;
            return c->e[i].val;
        }
    }
    return -1;
}

static void blru_put(BruteLRU *c, int key, int val) {
    for (int i = 0; i < CAP; i++) {
        if (c->e[i].used && c->e[i].key == key) {
            c->e[i].val = val;
            c->e[i].stamp = ++c->clock;
            return;
        }
    }
    int slot = -1;
    for (int i = 0; i < CAP; i++) if (!c->e[i].used) slot = i;
    if (slot < 0) {
        slot = 0;
        for (int i = 1; i < CAP; i++) if (c->e[i].stamp < c->e[slot].stamp) slot = i;
    }
    c->e[slot].used = 1;
    c->e[slot].key = key;
    c->e[slot].val = val;
    c->e[slot].stamp = ++c->clock;
}

typedef struct Node {
    int key, val;
    struct Node *prev, *next;
} Node;

typedef struct {
    Node nodes[CAP];
    int n;
    Node *head, *tail; /* head 最近，tail 最久 */
    int map_key[HSIZE];
    int map_idx[HSIZE];
    char map_used[HSIZE];
} FastLRU;

static void flru_init(FastLRU *c) {
    memset(c, 0, sizeof(*c));
}

static int fmap_find(FastLRU *c, int key) {
    unsigned h = (unsigned)key * 2654435761u;
    for (int k = 0; k < HSIZE; k++) {
        int p = (int)((h + (unsigned)k) % HSIZE);
        if (!c->map_used[p]) return -1;
        if (c->map_key[p] == key) return c->map_idx[p];
    }
    return -1;
}

static void fmap_put(FastLRU *c, int key, int idx) {
    unsigned h = (unsigned)key * 2654435761u;
    for (int k = 0; k < HSIZE; k++) {
        int p = (int)((h + (unsigned)k) % HSIZE);
        if (!c->map_used[p] || c->map_key[p] == key) {
            c->map_used[p] = 1;
            c->map_key[p] = key;
            c->map_idx[p] = idx;
            return;
        }
    }
}

static void fmap_del(FastLRU *c, int key) {
    unsigned h = (unsigned)key * 2654435761u;
    for (int k = 0; k < HSIZE; k++) {
        int p = (int)((h + (unsigned)k) % HSIZE);
        if (!c->map_used[p]) return;
        if (c->map_key[p] == key) {
            /* 简单线性探测删除：标记后重插后续，面试可讲清楚；这里容量小，重建 */
            c->map_used[p] = 0;
            int keys[HSIZE], idxs[HSIZE], m = 0;
            for (int i = 0; i < HSIZE; i++) {
                if (c->map_used[i]) {
                    keys[m] = c->map_key[i];
                    idxs[m] = c->map_idx[i];
                    m++;
                    c->map_used[i] = 0;
                }
            }
            for (int i = 0; i < m; i++) fmap_put(c, keys[i], idxs[i]);
            return;
        }
    }
}

static void flru_detach(FastLRU *c, Node *nd) {
    if (nd->prev) nd->prev->next = nd->next;
    else c->head = nd->next;
    if (nd->next) nd->next->prev = nd->prev;
    else c->tail = nd->prev;
    nd->prev = nd->next = NULL;
}

static void flru_front(FastLRU *c, Node *nd) {
    nd->prev = NULL;
    nd->next = c->head;
    if (c->head) c->head->prev = nd;
    c->head = nd;
    if (!c->tail) c->tail = nd;
}

static int flru_get(FastLRU *c, int key) {
    int idx = fmap_find(c, key);
    if (idx < 0) return -1;
    Node *nd = &c->nodes[idx];
    flru_detach(c, nd);
    flru_front(c, nd);
    return nd->val;
}

static void flru_put(FastLRU *c, int key, int val) {
    int idx = fmap_find(c, key);
    if (idx >= 0) {
        Node *nd = &c->nodes[idx];
        nd->val = val;
        flru_detach(c, nd);
        flru_front(c, nd);
        return;
    }
    Node *nd;
    if (c->n < CAP) {
        nd = &c->nodes[c->n];
        idx = c->n++;
    } else {
        nd = c->tail;
        idx = (int)(nd - c->nodes);
        flru_detach(c, nd);
        fmap_del(c, nd->key);
    }
    nd->key = key;
    nd->val = val;
    fmap_put(c, key, idx);
    flru_front(c, nd);
}

int main(void) {
    BruteLRU b;
    FastLRU f;
    blru_init(&b);
    flru_init(&f);

    blru_put(&b, 1, 1);
    flru_put(&f, 1, 1);
    blru_put(&b, 2, 2);
    flru_put(&f, 2, 2);
    QI_EQ_INT(blru_get(&b, 1), flru_get(&f, 1));
    blru_put(&b, 3, 3);
    flru_put(&f, 3, 3);
    blru_put(&b, 4, 4); /* 淘汰 2 */
    flru_put(&f, 4, 4);
    QI_EQ_INT(blru_get(&b, 2), -1);
    QI_EQ_INT(flru_get(&f, 2), -1);
    QI_EQ_INT(flru_get(&f, 1), 1);
    QI_EQ_INT(flru_get(&f, 3), 3);
    QI_EQ_INT(flru_get(&f, 4), 4);

    /* 更新已有 key 不增加容量占用 */
    flru_put(&f, 3, 30);
    QI_EQ_INT(flru_get(&f, 3), 30);
    QI_EQ_INT(flru_get(&f, 1), 1);

    /* 随机对照 */
    blru_init(&b);
    flru_init(&f);
    unsigned seed = 17;
    for (int t = 0; t < 200; t++) {
        seed = seed * 1103515245u + 12345u;
        int key = (int)(seed % 6);
        seed = seed * 1103515245u + 12345u;
        if (seed % 2) {
            int vb = blru_get(&b, key);
            int vf = flru_get(&f, key);
            QI_EQ_INT(vb, vf);
        } else {
            int val = (int)(seed % 100);
            blru_put(&b, key, val);
            flru_put(&f, key, val);
        }
    }
    return qi_report("38_lru");
}

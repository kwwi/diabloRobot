/*
 * 43 环形缓冲区（行情队列、日志环）
 * 用固定数组 + head/tail，避免频繁 memmove。满时拒绝写入或覆盖最旧数据。
 */
#include "qi_test.h"
#include <string.h>

#define CAP 8

typedef struct {
    int buf[CAP];
    int head; /* 下一个读 */
    int tail; /* 下一个写 */
    int size;
} Ring;

static void ring_init(Ring *r) { memset(r, 0, sizeof(*r)); }

static int ring_push(Ring *r, int x) {
    if (r->size == CAP) return 0;
    r->buf[r->tail] = x;
    r->tail = (r->tail + 1) % CAP;
    r->size++;
    return 1;
}

static int ring_pop(Ring *r, int *x) {
    if (r->size == 0) return 0;
    *x = r->buf[r->head];
    r->head = (r->head + 1) % CAP;
    r->size--;
    return 1;
}

int main(void) {
    Ring r;
    ring_init(&r);
    int x;
    QI_EQ_INT(ring_pop(&r, &x), 0);
    for (int i = 0; i < CAP; i++) QI_EQ_INT(ring_push(&r, i), 1);
    QI_EQ_INT(ring_push(&r, 99), 0);
    QI_EQ_INT(r.size, CAP);
    for (int i = 0; i < 3; i++) {
        QI_EQ_INT(ring_pop(&r, &x), 1);
        QI_EQ_INT(x, i);
    }
    /* 绕回写入 */
    QI_EQ_INT(ring_push(&r, 8), 1);
    QI_EQ_INT(ring_push(&r, 9), 1);
    QI_EQ_INT(ring_push(&r, 10), 1);
    QI_EQ_INT(r.size, CAP);
    int expect[] = {3, 4, 5, 6, 7, 8, 9, 10};
    for (int i = 0; i < CAP; i++) {
        QI_EQ_INT(ring_pop(&r, &x), 1);
        QI_EQ_INT(x, expect[i]);
    }
    QI_EQ_INT(ring_pop(&r, &x), 0);
    return qi_report("43_ring_buffer");
}

/*
 * 45 单生产者单消费者无锁环形队列（量化开发常考 SPSC）
 * 生产者只改 tail，消费者只改 head。索引用原子变量，容量为 2 的幂，用掩码取模。
 * 这里用 C11 atomics，演示正确的 acquire/release 配对。
 */
#include "qi_test.h"
#include <pthread.h>
#include <stdatomic.h>
#include <stdint.h>

#define CAP 1024 /* 2 的幂 */
#define MASK (CAP - 1)
#define NMSG 100000

typedef struct {
    int buf[CAP];
    atomic_uint head;
    atomic_uint tail;
} Spsc;

static void spsc_init(Spsc *q) {
    atomic_store(&q->head, 0);
    atomic_store(&q->tail, 0);
}

static int spsc_push(Spsc *q, int x) {
    unsigned t = atomic_load_explicit(&q->tail, memory_order_relaxed);
    unsigned h = atomic_load_explicit(&q->head, memory_order_acquire);
    if (t - h >= CAP) return 0;
    q->buf[t & MASK] = x;
    atomic_store_explicit(&q->tail, t + 1, memory_order_release);
    return 1;
}

static int spsc_pop(Spsc *q, int *x) {
    unsigned h = atomic_load_explicit(&q->head, memory_order_relaxed);
    unsigned t = atomic_load_explicit(&q->tail, memory_order_acquire);
    if (h == t) return 0;
    *x = q->buf[h & MASK];
    atomic_store_explicit(&q->head, h + 1, memory_order_release);
    return 1;
}

static Spsc gq;
static atomic_int prod_done;

static void *producer(void *arg) {
    (void)arg;
    for (int i = 0; i < NMSG; i++) {
        while (!spsc_push(&gq, i)) {
        }
    }
    atomic_store(&prod_done, 1);
    return NULL;
}

static void *consumer(void *arg) {
    long long *sum = arg;
    int got = 0;
    int expect = 0;
    while (got < NMSG) {
        int x;
        if (spsc_pop(&gq, &x)) {
            if (x != expect) {
                *sum = -1;
                return NULL;
            }
            *sum += x;
            expect++;
            got++;
        }
    }
    return NULL;
}

int main(void) {
    spsc_init(&gq);
    int x;
    QI_EQ_INT(spsc_pop(&gq, &x), 0);
    QI_EQ_INT(spsc_push(&gq, 7), 1);
    QI_EQ_INT(spsc_pop(&gq, &x), 1);
    QI_EQ_INT(x, 7);

    /* 填满 */
    spsc_init(&gq);
    for (int i = 0; i < CAP; i++) QI_EQ_INT(spsc_push(&gq, i), 1);
    QI_EQ_INT(spsc_push(&gq, 1), 0);
    for (int i = 0; i < CAP; i++) {
        QI_EQ_INT(spsc_pop(&gq, &x), 1);
        QI_EQ_INT(x, i);
    }

    spsc_init(&gq);
    atomic_store(&prod_done, 0);
    pthread_t tp, tc;
    long long sum = 0;
    pthread_create(&tc, NULL, consumer, &sum);
    pthread_create(&tp, NULL, producer, NULL);
    pthread_join(tp, NULL);
    pthread_join(tc, NULL);
    long long expect_sum = (long long)(NMSG - 1) * NMSG / 2;
    QI_CHECK(sum == expect_sum);
    return qi_report("45_spsc_ring");
}

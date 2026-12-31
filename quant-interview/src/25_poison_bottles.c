/*
 * 25 1000 瓶药水，1 瓶有毒，10 只老鼠（非凸面经）
 * 每只老鼠喝或不喝，构成 10 bit，最多区分 2^10 = 1024 瓶。
 * 暴力思维：一只一只试，最坏 999 次（串行且只有一次试验机会时不够）。
 * 最优：二进制编码，一次试验（老鼠死亡与否给出 bit）。
 */
#include "qi_test.h"

/* 瓶子编号 0..n-1，老鼠 0..mice-1。返回老鼠 mask：第 b 位为 1 表示老鼠 b 喝了该瓶。 */
static unsigned encode(int bottle) { return (unsigned)bottle; }

static int decode(unsigned dead_mask) { return (int)dead_mask; }

static int min_mice(int bottles) {
    int m = 0;
    int cap = 1;
    while (cap < bottles) {
        cap *= 2;
        m++;
    }
    return m;
}

int main(void) {
    QI_EQ_INT(min_mice(1000), 10);
    QI_EQ_INT(min_mice(1024), 10);
    QI_EQ_INT(min_mice(1025), 11);
    QI_EQ_INT(min_mice(1), 0);
    QI_EQ_INT(min_mice(2), 1);

    /* 模拟：真正毒药是 731，老鼠按 bit 喝，死亡集合应能还原 731 */
    int poison = 731;
    unsigned dead = 0;
    for (int mouse = 0; mouse < 10; mouse++) {
        int drank_poison = (encode(poison) >> mouse) & 1u;
        if (drank_poison) dead |= 1u << mouse;
    }
    QI_EQ_INT(decode(dead), poison);

    /* 每瓶编码唯一 */
    for (int i = 0; i < 1000; i++) {
        QI_EQ_INT(decode(encode(i)), i);
        for (int j = i + 1; j < 1000; j++) QI_CHECK(encode(i) != encode(j));
    }
    return qi_report("25_poison_bottles");
}

/*
 * 37 无重复字符的最长子串
 * 暴力：枚举起点终点并检查重复 O(n^3) 或 O(n^2)。
 * 优化：滑动窗口 + 上次出现位置，O(n)。
 */
#include "qi_test.h"
#include <string.h>

static int unique_brute(const char *s) {
    int n = (int)strlen(s), best = 0;
    for (int i = 0; i < n; i++) {
        int seen[256] = {0};
        for (int j = i; j < n; j++) {
            unsigned char c = (unsigned char)s[j];
            if (seen[c]) break;
            seen[c] = 1;
            if (j - i + 1 > best) best = j - i + 1;
        }
    }
    return best;
}

static int unique_fast(const char *s) {
    int last[256];
    for (int i = 0; i < 256; i++) last[i] = -1;
    int best = 0, left = 0;
    for (int i = 0; s[i]; i++) {
        unsigned char c = (unsigned char)s[i];
        if (last[c] >= left) left = last[c] + 1;
        last[c] = i;
        if (i - left + 1 > best) best = i - left + 1;
    }
    return best;
}

int main(void) {
    QI_EQ_INT(unique_brute("abcabcbb"), 3);
    QI_EQ_INT(unique_fast("abcabcbb"), 3);
    QI_EQ_INT(unique_fast("bbbbb"), 1);
    QI_EQ_INT(unique_fast("pwwkew"), 3);
    QI_EQ_INT(unique_fast(""), 0);
    QI_EQ_INT(unique_fast("au"), 2);
    QI_EQ_INT(unique_brute("dvdf"), unique_fast("dvdf"));
    QI_EQ_INT(unique_fast("dvdf"), 3);
    return qi_report("37_longest_unique");
}

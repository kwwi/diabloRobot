#ifndef QI_TEST_H
#define QI_TEST_H

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static int qi_fails = 0;
static int qi_checks = 0;

#define QI_CHECK(cond)                                                         \
    do {                                                                       \
        qi_checks++;                                                           \
        if (!(cond)) {                                                         \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);     \
            qi_fails++;                                                        \
        }                                                                      \
    } while (0)

#define QI_EQ_INT(a, b)                                                        \
    do {                                                                       \
        long long _a = (long long)(a);                                         \
        long long _b = (long long)(b);                                         \
        qi_checks++;                                                           \
        if (_a != _b) {                                                        \
            fprintf(stderr, "FAIL %s:%d: %s=%lld %s=%lld\n", __FILE__,         \
                    __LINE__, #a, _a, #b, _b);                                 \
            qi_fails++;                                                        \
        }                                                                      \
    } while (0)

#define QI_NEAR(a, b, eps)                                                     \
    do {                                                                       \
        double _a = (double)(a);                                               \
        double _b = (double)(b);                                               \
        double _e = (double)(eps);                                             \
        qi_checks++;                                                           \
        if (!(fabs(_a - _b) <= _e)) {                                          \
            fprintf(stderr, "FAIL %s:%d: %s=%.12g %s=%.12g eps=%.3g\n",        \
                    __FILE__, __LINE__, #a, _a, #b, _b, _e);                   \
            qi_fails++;                                                        \
        }                                                                      \
    } while (0)

static int qi_report(const char *name) {
    if (qi_fails) {
        fprintf(stderr, "%s: %d/%d checks failed\n", name, qi_fails, qi_checks);
        return 1;
    }
    printf("%s: PASS (%d checks)\n", name, qi_checks);
    return 0;
}

#endif

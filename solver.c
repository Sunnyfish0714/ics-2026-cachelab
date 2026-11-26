/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"


#include "solver.h"

static int all_resident(int count, uint32_t stride)
{
    cache_flush();
    for (int i = 0; i < count; ++i) {
        cache_load((uint32_t)i * stride);
    }
    for (int i = 0; i < count; ++i) {
        if (!cache_load((uint32_t)i * stride)) {
            return 0;
        }
    }
    return 1;
}

static int survives(int E, uint32_t stride, int target)
{
    cache_flush();
    for (int i = 0; i < E; ++i) {
        cache_load((uint32_t)i * stride);
    }
    cache_load(0);
    cache_load((uint32_t)E * stride);
    return cache_load((uint32_t)target * stride);
}

void solve(void)
{
    int b = 3;
    cache_flush();
    cache_load(0);
    while (b < 7 && cache_load(1u << b)) {
        ++b;
    }

    const uint32_t same_set_stride = 1u << (b + 9);
    int E = 1;
    while (E < 16 && all_resident(E + 1, same_set_stride)) {
        ++E;
    }

    int s = 1;
    while (s < 9 && all_resident(E + 1, 1u << (b + s))) {
        ++s;
    }

    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);

    int policy = POLICY_LRU;
    if (E > 1) {
        int kept_first = 0;
        int kept_second = 0;

        for (int trial = 0; trial < 64; ++trial) {
            kept_first |= survives(E, same_set_stride, 0);
            kept_second |= survives(E, same_set_stride, 1);

            if (kept_first && kept_second) {
                policy = POLICY_RANDOM;
                break;
            }
        }

        if (!kept_first && kept_second) {
            policy = POLICY_FIFO;
        }
    }

    report(b, s, E, policy, write_allocate);
}

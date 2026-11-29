/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

static int all_fit(uint32_t stride, int count)
{
    cache_flush();
    for (int i = 0; i < count; ++i)
        cache_load((uint32_t)i * stride);

    for (int i = 0; i < count; ++i) {
        if (!cache_load((uint32_t)i * stride))
            return 0;
    }
    return 1;
}

static int find_policy(uint32_t stride, int E)
{
    if (E == 1)
        return POLICY_LRU;

    int could_be_lru = 1;
    int could_be_fifo = 1;

    for (int trial = 0; trial < 48 && (could_be_lru || could_be_fifo); ++trial) {
        cache_flush();
        for (int i = 0; i < E; ++i)
            cache_load((uint32_t)i * stride);

        cache_load(0);
        cache_load((uint32_t)E * stride);

        int probe = trial % 2;
        int hit = cache_load((uint32_t)probe * stride);
        could_be_lru &= (hit == (probe == 0));
        could_be_fifo &= (hit == (probe == 1));
    }

    if (could_be_lru)
        return POLICY_LRU;
    if (could_be_fifo)
        return POLICY_FIFO;
    return POLICY_RANDOM;
}

void solve(void){
    cache_flush();
    cache_load(0);
    int b = 0;
    while (cache_load(1u << b))
        ++b;

    uint32_t stride = 1u << (b + 9);
    int E = 1;
    while (all_fit(stride, E + 1))
        ++E;

    int s = 1;
    while (all_fit(1u << (b + s), E + 1))
        ++s;

    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);

    int policy = find_policy(1u << (b + s), E);
    report(b, s, E, policy, write_allocate);
}

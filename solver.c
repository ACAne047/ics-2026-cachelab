/*
 * solver.c - Cache Lab Bonus: reverse-engineer an unknown cache.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

/* Legal mystery-cache parameter domain: b in 3..7, s in 1..9, E <= 16. */
#define MAX_B 7
#define MAX_S 9
#define MAX_E 16
#define POLICY_TRIALS 40

void solve(void)
{
    int b = 0;
    int s = MAX_S;
    int E = 1;
    int policy = POLICY_LRU;
    int write_allocate;

    /* 1. Block offset bits b (3..7); misses at first offset >= 2^b since s >= 1. */
    cache_flush();
    cache_load(0);
    while (b <= MAX_B && cache_load(1u << b))
        b++;

    /* 2. Write-allocate policy (0 or 1). */
    cache_flush();
    cache_store(0);
    write_allocate = cache_load(0);

    /* 3. Associativity E (1..16) via Pigeonhole Principle on set 0.
     * Since b <= MAX_B (7) and MAX_S = 9, b + MAX_S <= 16 and k <= MAX_E (16),
     * so k * (1u << (b + MAX_S)) <= 16 * 2^16 = 1,048,576 < 2^32. */
    uint32_t big_stride = 1u << (b + MAX_S); /* s <= 9 guarantees set 0 */
    for (int n = 1; n <= MAX_E + 1; n++) {
        cache_flush();
        for (int k = 0; k < n; k++)
            cache_load((uint32_t)k * big_stride);
        int all_hit = 1;
        for (int k = 0; k < n; k++) {
            if (!cache_load((uint32_t)k * big_stride)) {
                all_hit = 0;
                break;
            }
        }
        if (!all_hit) {
            E = n - 1;
            break;
        }
    }

    /* 4. Set index bits s (1..9). */
    for (int s_try = 1; s_try <= MAX_S; s_try++) {
        uint32_t stride = 1u << (b + s_try);
        cache_flush();
        for (int k = 0; k <= E; k++)
            cache_load((uint32_t)k * stride);
        int all_hit = 1;
        for (int k = 0; k <= E; k++) {
            if (!cache_load((uint32_t)k * stride)) {
                all_hit = 0;
                break;
            }
        }
        if (!all_hit) {
            s = s_try;
            break;
        }
    }

    /* 5. Replacement policy (LRU, FIFO, RANDOM) when E >= 2. */
    if (E >= 2) {
        uint32_t stride = 1u << (b + s);
        int could_be_lru = 1;
        int could_be_fifo = 1;

        for (int t = 0; t < POLICY_TRIALS && (could_be_lru || could_be_fifo); t++) {
            /* Trial A: fill 0..E-1, hit 0, insert E -> LRU keeps 0, FIFO evicts 0 */
            cache_flush();
            for (int k = 0; k < E; k++)
                cache_load((uint32_t)k * stride);
            cache_load(0);
            cache_load((uint32_t)E * stride);
            int h0 = cache_load(0);
            if (h0 != 1)
                could_be_lru = 0;
            if (h0 != 0)
                could_be_fifo = 0;

            /* Trial B: fill 0..E-1, hit 0, insert E -> LRU evicts 1, FIFO keeps 1 */
            cache_flush();
            for (int k = 0; k < E; k++)
                cache_load((uint32_t)k * stride);
            cache_load(0);
            cache_load((uint32_t)E * stride);
            int h1 = cache_load(stride);
            if (h1 != 0)
                could_be_lru = 0;
            if (h1 != 1)
                could_be_fifo = 0;
        }

        if (could_be_lru)
            policy = POLICY_LRU;
        else if (could_be_fifo)
            policy = POLICY_FIFO;
        else
            policy = POLICY_RANDOM;
    }

    report(b, s, E, policy, write_allocate);
}

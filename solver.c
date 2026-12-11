/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void) {
  int b = 0;

  /* Load block 0. The first power-of-two offset that misses is its size. */
  cache_flush();
  cache_load(0);
  while (b < 31 && cache_load(1u << b))
    b++;

  /* TODO: Find s, E, policy and write_allocate, then report them here. */
  uint32_t D = 1u << (b + 9);
  int E = 0;

  for (int n = 1; n <= 17; n++) {
    cache_flush();
    for (int i = 0; i < n; i++)
      cache_load(i * D);
    int all_hit = 1;
    for (int i = 0; i < n; i++) {
      if (!cache_load(i * D)) {
        all_hit = 0;
        break;
      }
    }
    if (!all_hit) {
      E = n - 1;
      break;
    }
  }
  int s = 0;

  for (int k = 1; k <= 9; k++) {
    uint32_t step = 1u << (b + k);
    cache_flush();
    for (int i = 0; i <= E; i++)
      cache_load(i * step);
    int all_hit = 1;
    for (int i = 0; i <= E; i++) {
      if (!cache_load(i * step)) {
        all_hit = 0;
        break;
      }
    }
    if (!all_hit) {
      s = k;
      break;
    }
  }
  cache_flush();
  cache_store(0);
  int write_allocate = cache_load(0);

  int policy = POLICY_LRU;
  if (E > 1) {
    int count = 0;
    for (int r = 0; r < 512; r++) {
      cache_flush();
      for (int i = 0; i < E; i++)
        cache_load(i * D);
      cache_load(0);
      cache_load(E * D);
      count += cache_load(0);
    }
    if (count == 512)
      policy = POLICY_LRU;
    else if (count == 0)
      policy = POLICY_FIFO;
    else
      policy = POLICY_RANDOM;
  }
  report(b, s, E, policy, write_allocate);
}

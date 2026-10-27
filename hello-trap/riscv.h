#pragma once

#include <stdint.h>

static inline uint32_t
r_mepc(void)
{
    uint32_t x;
    asm volatile("csrr %0, mepc" : "=r"(x));
    return x;
}

static inline void
w_mepc(uint32_t x)
{
  asm volatile("csrw mepc, %0" : : "r"(x));
}

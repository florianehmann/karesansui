#pragma once

#define MSTATUS_MPP_MASK    (3 << 11)
#define MSTATUS_MPP_M       (3 << 11)
#define MSTATUS_MPP_S       (1 << 11)
#define MSTATUS_MPP_U       (0 << 11)

#define CAUSE_ILLEGAL_INSTR 2
#define CAUSE_ECALL_FROM_M  11

#ifndef __ASSEMBLER__

#include <stdint.h>

// --- mstatus, Machine Status Register ---

static inline uint32_t
r_mstatus(void)
{
    uint32_t x;
    asm volatile("csrr %0, mstatus" : "=r"(x));
    return x;
}

// --- mepc ---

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

// --- mcause, Machine Cause Register ---

static inline uint32_t
r_mcause(void)
{
    uint32_t x;
    asm volatile("csrr %0, mcause" : "=r"(x));
    return x;
}

#endif // __ASSEMBLER__

#pragma once

#define SSTATUS_SIE             (1u << 1)
#define SSTATUS_SPIE            (1u << 5)
#define SSTATUS_SPP             (1u << 8)

#define SCAUSE_EXC_CODE_MASK    0x7fffffffUL

#define SIE_STIE                (1u << 5)

#define CAUSE_ILLEGAL_INSTR     2
#define CAUSE_TIMER             5
#define CAUSE_ECALL_FROM_U      8
#define CAUSE_ECALL_FROM_S      9

#ifndef __ASSEMBLER__

#include <stdint.h>

// --- read time value ---
static inline uint64_t
r_time(void)
{
    uint32_t hi_first, hi_second, lo;
    do { // NOLINT(bugprone-infinite-loop), break condition variables are indeed updated by assembly
        asm volatile("rdtimeh %0" : "=r"(hi_first));
        asm volatile("rdtime %0" : "=r"(lo));
        asm volatile("rdtimeh %0" : "=r"(hi_second));
    } while (hi_first != hi_second);

    return (((uint64_t) hi_first) << 32) | lo;
}

// --- Hart ID, kept in tp by convention ---
static inline uint32_t
get_hart_id(void)
{
    uint32_t x;
    asm volatile("mv %0, tp" : "=r"(x));
    return x;
}

// --- sie, Supervisor Interrupt Enable Register ---

static inline uint32_t
r_sie(void)
{
    uint32_t x;
    asm volatile("csrr %0, sie" : "=r"(x));
    return x;
}

static inline void
w_sie(uint32_t x)
{
    asm volatile("csrw sie, %0" : : "r"(x));
}

// --- sstatus, Supervisor Status Register ---

static inline uint32_t
r_sstatus(void)
{
    uint32_t x;
    asm volatile("csrr %0, sstatus" : "=r"(x));
    return x;
}

static inline void
w_sstatus(uint32_t x)
{
    asm volatile("csrw sstatus, %0" : : "r"(x));
}

// --- sscratch, Supervisor Scratch Register ---

static inline uint32_t
r_sscratch(void)
{
    uint32_t x;
    asm volatile("csrr %0, sscratch" : "=r"(x));
    return x;
}

static inline void
w_sscratch(uint32_t x)
{
    asm volatile("csrw sscratch, %0" : : "r"(x));
}

// --- sepc, Supervisor Exception Program Counter ---

static inline uint32_t
r_sepc(void)
{
    uint32_t x;
    asm volatile("csrr %0, sepc" : "=r"(x));
    return x;
}

static inline void
w_sepc(uint32_t x)
{
    asm volatile("csrw sepc, %0" : : "r"(x));
}

// --- scause, Supervisor Cause Register ---

static inline uint32_t
r_scause(void)
{
    uint32_t x;
    asm volatile("csrr %0, scause" : "=r"(x));
    return x;
}

// --- stval, Supervisor Trap Value ---

static inline uint32_t
r_stval(void)
{
    uint32_t x;
    asm volatile("csrr %0, stval" : "=r"(x));
    return x;
}

// --- ecall ---

static inline void
ecall(void)
{
    asm volatile("ecall" ::: "memory");
}

// --- interrupts ---

static inline int
interrupts_enabled(void)
{
    return ((r_sstatus() & SSTATUS_SIE) != 0);
}

static inline void
enable_interrupts(void)
{
    w_sstatus(r_sstatus() | SSTATUS_SIE);
}

static inline void
disable_interrupts(void)
{
    w_sstatus(r_sstatus() & ~SSTATUS_SIE);
}

#endif // __ASSEMBLER__

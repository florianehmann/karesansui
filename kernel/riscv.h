#pragma once

// TODO rename constants for supervisor mode

#define MSTATUS_MIE             (1 << 3)
#define MSTATUS_MPIE            (1 << 7)
#define MSTATUS_MPP_MASK        (3 << 11)
#define MSTATUS_MPP_M           (3 << 11)
#define MSTATUS_MPP_S           (1 << 11)
#define MSTATUS_MPP_U           (0 << 11)

#define MCAUSE_EXC_CODE_MASK    0x7fffffffUL

#define MIE_MTIE                (1 << 7)

#define CAUSE_ILLEGAL_INSTR     2
#define CAUSE_TIMER             7
#define CAUSE_ECALL_FROM_U      8
#define CAUSE_ECALL_FROM_S      9
#define CAUSE_ECALL_FROM_M      11

// TODO: find better place for it
#define CLINT                   0x02000000UL
#define MTIME_L                 (*(volatile uint32_t *) (CLINT + 0xbff8))
#define MTIME_H                 (*(volatile uint32_t *) (CLINT + 0xbff8 + 4))
#define MTIMECMP(h)             (*(volatile uint64_t *) (CLINT + 0x4000 + 8*(h)))

#ifndef __ASSEMBLER__

#include <stdint.h>

// --- timer reading and writing ---
// TODO replace with SBI call
static inline uint64_t
r_mtime(void)
{
    uint32_t mtime_h, mtime_l;
    do {
        mtime_h = MTIME_H;
        mtime_l = MTIME_L;
    } while (mtime_h != MTIME_H);

    return (((uint64_t) mtime_h) << 32) | mtime_l;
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
    return ((r_sstatus() & MSTATUS_MIE) != 0);
}

static inline void
enable_interrupts(void)
{
    w_sstatus(r_sstatus() | MSTATUS_MIE);
}

static inline void
disable_interrupts(void)
{
    w_sstatus(r_sstatus() & ~MSTATUS_MIE);
}

#endif // __ASSEMBLER__

#pragma once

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

// --- mhartid, Machine Hart ID ---
static inline uint32_t
r_mhartid(void)
{
    uint32_t x;
    asm volatile("csrr %0, mhartid" : "=r"(x));
    return x;
}

// --- mie, Machine Interrupt Enable Register ---

static inline uint32_t
r_mie(void)
{
    uint32_t x;
    asm volatile("csrr %0, mie" : "=r"(x));
    return x;
}

static inline void
w_mie(uint32_t x)
{
    asm volatile("csrw mie, %0" : : "r"(x));
}

// --- mstatus, Machine Status Register ---

static inline uint32_t
r_mstatus(void)
{
    uint32_t x;
    asm volatile("csrr %0, mstatus" : "=r"(x));
    return x;
}

static inline void
w_mstatus(uint32_t x)
{
    asm volatile("csrw mstatus, %0" : : "r"(x));
}

// --- mscratch, Machine Scratch Register ---

static inline uint32_t
r_mscratch(void)
{
    uint32_t x;
    asm volatile("csrr %0, mscratch" : "=r"(x));
    return x;
}

static inline void
w_mscratch(uint32_t x)
{
    asm volatile("csrw mscratch, %0" : : "r"(x));
}

// --- mepc, Machine Exception Program Counter ---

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

// --- mtval, Machine Trap Value ---

static inline uint32_t
r_mtval(void)
{
    uint32_t x;
    asm volatile("csrr %0, mtval" : "=r"(x));
    return x;
}

// --- pmpaddr, Physical Memory Protection Address ---

static inline void
w_pmpaddr0(uint32_t x)
{
    asm volatile("csrw pmpaddr0, %0" : : "r"(x));
}

// --- pmpcfg, Physical Memory Protection Configuration ---

static inline void
w_pmpcfg0(uint8_t x)
{
    asm volatile("csrw pmpcfg0, %0" : : "r"(x));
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
    return ((r_mstatus() & MSTATUS_MIE) != 0);
}

static inline void
enable_interrupts(void)
{
    w_mstatus(r_mstatus() | MSTATUS_MIE);
}

static inline void
disable_interrupts(void)
{
    w_mstatus(r_mstatus() & ~MSTATUS_MIE);
}

#endif // __ASSEMBLER__

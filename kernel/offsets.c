#pragma clang diagnostic ignored "-Wc23-extensions"

#include <stddef.h>
#include "offsets.h"
#include "proc.h"

_Static_assert(sizeof(struct trapframe) == TF_SIZE);

_Static_assert(offsetof(struct trapframe, kernel_satp)  == TF_KERNEL_SATP);
_Static_assert(offsetof(struct trapframe, kernel_sp)    == TF_KERNEL_SP);
_Static_assert(offsetof(struct trapframe, kernel_trap)  == TF_KERNEL_TRAP);
_Static_assert(offsetof(struct trapframe, user_pc)      == TF_USER_PC);
_Static_assert(offsetof(struct trapframe, kernel_tp)    == TF_KERNEL_TP);
_Static_assert(offsetof(struct trapframe, ra)           == TF_RA);
_Static_assert(offsetof(struct trapframe, sp)           == TF_SP);
_Static_assert(offsetof(struct trapframe, gp)           == TF_GP);
_Static_assert(offsetof(struct trapframe, tp)           == TF_TP);
_Static_assert(offsetof(struct trapframe, t0)           == TF_T0);
_Static_assert(offsetof(struct trapframe, t1)           == TF_T1);
_Static_assert(offsetof(struct trapframe, t2)           == TF_T2);
_Static_assert(offsetof(struct trapframe, s0)           == TF_S0);
_Static_assert(offsetof(struct trapframe, s1)           == TF_S1);
_Static_assert(offsetof(struct trapframe, a0)           == TF_A0);
_Static_assert(offsetof(struct trapframe, a1)           == TF_A1);
_Static_assert(offsetof(struct trapframe, a2)           == TF_A2);
_Static_assert(offsetof(struct trapframe, a3)           == TF_A3);
_Static_assert(offsetof(struct trapframe, a4)           == TF_A4);
_Static_assert(offsetof(struct trapframe, a5)           == TF_A5);
_Static_assert(offsetof(struct trapframe, a6)           == TF_A6);
_Static_assert(offsetof(struct trapframe, a7)           == TF_A7);
_Static_assert(offsetof(struct trapframe, s2)           == TF_S2);
_Static_assert(offsetof(struct trapframe, s3)           == TF_S3);
_Static_assert(offsetof(struct trapframe, s4)           == TF_S4);
_Static_assert(offsetof(struct trapframe, s5)           == TF_S5);
_Static_assert(offsetof(struct trapframe, s6)           == TF_S6);
_Static_assert(offsetof(struct trapframe, s7)           == TF_S7);
_Static_assert(offsetof(struct trapframe, s8)           == TF_S8);
_Static_assert(offsetof(struct trapframe, s9)           == TF_S9);
_Static_assert(offsetof(struct trapframe, s10)          == TF_S10);
_Static_assert(offsetof(struct trapframe, s11)          == TF_S11);
_Static_assert(offsetof(struct trapframe, t3)           == TF_T3);
_Static_assert(offsetof(struct trapframe, t4)           == TF_T4);
_Static_assert(offsetof(struct trapframe, t5)           == TF_T5);
_Static_assert(offsetof(struct trapframe, t6)           == TF_T6);

#include "offsets.h"
#include "riscv.h"

.globl userret

.macro STORE_CONTEXT
    addi    sp, sp, -64
    sw      t0, 60(sp)
    sw      t1, 56(sp)
    sw      t2, 52(sp)
    sw      t3, 48(sp)
    sw      t4, 44(sp)
    sw      t5, 40(sp)
    sw      t6, 36(sp)
    sw      a0, 32(sp)
    sw      a1, 28(sp)
    sw      a2, 24(sp)
    sw      a3, 20(sp)
    sw      a4, 16(sp)
    sw      a5, 12(sp)
    sw      a6, 8(sp)
    sw      a7, 4(sp)
    sw      ra, 0(sp)
.endm

.macro RESTORE_CONTEXT
    lw      t0, 60(sp)
    lw      t1, 56(sp)
    lw      t2, 52(sp)
    lw      t3, 48(sp)
    lw      t4, 44(sp)
    lw      t5, 40(sp)
    lw      t6, 36(sp)
    lw      a0, 32(sp)
    lw      a1, 28(sp)
    lw      a2, 24(sp)
    lw      a3, 20(sp)
    lw      a4, 16(sp)
    lw      a5, 12(sp)
    lw      a6, 8(sp)
    lw      a7, 4(sp)
    lw      ra, 0(sp)
    addi    sp, sp, 64
.endm

.macro SAVE_USER_REGS base
    sw      ra, TF_RA(\base)
    sw      gp, TF_GP(\base)
    sw      tp, TF_TP(\base)
    sw      t0, TF_T0(\base)
    sw      t1, TF_T1(\base)
    sw      t2, TF_T2(\base)
    sw      s0, TF_S0(\base)
    sw      s1, TF_S1(\base)
    sw      a0, TF_A0(\base)
    sw      a1, TF_A1(\base)
    sw      a2, TF_A2(\base)
    sw      a3, TF_A3(\base)
    sw      a4, TF_A4(\base)
    sw      a5, TF_A5(\base)
    sw      a6, TF_A6(\base)
    sw      a7, TF_A7(\base)
    sw      s2, TF_S2(\base)
    sw      s3, TF_S3(\base)
    sw      s4, TF_S4(\base)
    sw      s5, TF_S5(\base)
    sw      s6, TF_S6(\base)
    sw      s7, TF_S7(\base)
    sw      s8, TF_S8(\base)
    sw      s9, TF_S9(\base)
    sw      s10, TF_S10(\base)
    sw      s11, TF_S11(\base)
    sw      t3, TF_T3(\base)
    sw      t4, TF_T4(\base)
    sw      t5, TF_T5(\base)
    sw      t6, TF_T6(\base)
.endm

.macro RESTORE_USER_REGS base
    lw      ra, TF_RA(\base)
    lw      gp, TF_GP(\base)
    lw      tp, TF_TP(\base)
    lw      t0, TF_T0(\base)
    lw      t1, TF_T1(\base)
    lw      t2, TF_T2(\base)
    lw      s0, TF_S0(\base)
    lw      s1, TF_S1(\base)
    lw      a0, TF_A0(\base)
    lw      a1, TF_A1(\base)
    lw      a2, TF_A2(\base)
    lw      a3, TF_A3(\base)
    lw      a4, TF_A4(\base)
    lw      a5, TF_A5(\base)
    lw      a6, TF_A6(\base)
    lw      a7, TF_A7(\base)
    lw      s2, TF_S2(\base)
    lw      s3, TF_S3(\base)
    lw      s4, TF_S4(\base)
    lw      s5, TF_S5(\base)
    lw      s6, TF_S6(\base)
    lw      s7, TF_S7(\base)
    lw      s8, TF_S8(\base)
    lw      s9, TF_S9(\base)
    lw      s10, TF_S10(\base)
    lw      s11, TF_S11(\base)
    lw      t3, TF_T3(\base)
    lw      t4, TF_T4(\base)
    lw      t5, TF_T5(\base)
    lw      t6, TF_T6(\base)
.endm

# align to 4 bytes because low two bits of mtvec are the mode field
.balign 4
.globl trap_entry
trap_entry:
    # sp can be set to arbitrary value by user mode code
    # can't be trusted here
    # mscratch is zero if trap came from M mode and a pointer to a
    # process trapframe if it came from U mode
    csrrw   sp, mscratch, sp

    # user path
    bnez    sp, .Ltrap_handler_body_user

    # zero has been in mscratch -> trap came from kernel
    # sp was already for kernel stack -> swap back
    csrrw   sp, mscratch, sp

.Ltrap_handler_body_kernel:
    # mscratch now holds zero since the trap came from M mode
    STORE_CONTEXT
    call    trap_handler
    RESTORE_CONTEXT
    mret

.Ltrap_handler_body_user:
    # sp holds pointer to process trapframe
    # mscratch holds user sp

    SAVE_USER_REGS sp

    # store user sp, put trapframe pointer in s0
    mv      s0, sp
    csrrw   sp, mscratch, sp
    sw      sp, TF_SP(s0)

    # set mscratch to zero to follow convention for kernel code
    csrw    mscratch, zero

    # store user pc
    csrr    t0, mepc
    sw      t0, TF_USER_PC(s0)

    # switch to kernel stack
    lw      sp, TF_KERNEL_SP(s0)

    # trapframe is now up to date and mscratch is zero
    # as it should be in kernel code

    call    user_trap_handler

userret:
    # prepare_return has placed trapframe pointer back in mscratch
    csrr    sp, mscratch
    RESTORE_USER_REGS sp
    lw      sp, TF_SP(sp)
    mret


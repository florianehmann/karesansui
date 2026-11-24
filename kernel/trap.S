#include "offsets.h"
#include "riscv.h"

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

# align to 4 bytes because low two bits of mtvec are the mode field
.balign 4
.globl trap_entry
trap_entry:
    # sp can be set to arbitrary value by user mode code
    # can't be trusted here
    # we use the kernel stack with pointer parked in mscratch
    # atomically swap sp and mscratch
    csrrw   sp, mscratch, sp

    # non-zero value was stored in mscratch before the swap with sp
    # was kernel stack pointer that is now in sp -> continue
    bnez    sp, .Ltrap_handler_body

    # zero has been in mscratch -> trap came from kernel
    # sp was already for kernel stack -> swap back
    csrrw   sp, mscratch, sp

.Ltrap_handler_body:
    STORE_CONTEXT

    # mscratch now holds zero if the trap came from M mode
    # and the user sp if it came from a process in U mode

    call    trap_handler
    li      t0, MSTATUS_MPP_M
    beq     a0, t0, .Ltrap_handler_exit_to_M

.Ltrap_handler_exit_to_S_or_U:
    RESTORE_CONTEXT

    # restore unprivileged sp and keep kernel sp in mscratch
    csrrw   sp, mscratch, sp

    mret

.Ltrap_handler_exit_to_M:
    RESTORE_CONTEXT

    mret


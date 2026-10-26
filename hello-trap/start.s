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


.section .text.init
    .globl  _start
_start:
    la      sp, __stack_top

    # by convention keep 0 in mscratch while kernel code runs
    # signaling sp is trustworthy kernel stack pointer
    csrw    mscratch, zero

    la      t0, __bss_start
    la      t1, __bss_end
1:
    bgeu    t0, t1, 2f
    sw      zero, 0(t0)
    addi    t0, t0, 4
    j       1b
2:
    call    set_up_handler
    call    main

3:  j       3b

set_up_handler:
    la      t0, trap_handler            # address of trap handler
    csrw    mtvec, t0                   # writes t0 into CSR mtvec
    ret

# align to 4 bytes because low two bits of mtvec are mode field
.balign 4
trap_handler:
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

    # do a thing
    li      a0, 'A'
    call    putc

    # clobber harder
    li      t1, 0

    # advance mepc to point to instruction after trap origin
    # TODO only do this for exceptions, not for interrupts
    csrr    t0, mepc
    addi    t0, t0, 4                   # TODO assumes uncompressed instructions
    csrw    mepc, t0

    # figure out which mode we return to
    csrr    t0, mstatus
    srli    t0, t0, 11                  # MPP is bits 12:11, shift to 1:0
    andi    t0, t0, 0b11                # keep only MPP bits
    li      t1, 0b11                    # MPP = 11 -> return to M-mode
    beq     t0, t1, .Ltrap_handler_exit_to_M

.Ltrap_handler_exit_to_S_or_U:
    RESTORE_CONTEXT

    # restore unprivileged sp and keep kernel sp in mscratch
    csrrw   sp, mscratch, sp

    mret

.Ltrap_handler_exit_to_M:
    RESTORE_CONTEXT

    mret


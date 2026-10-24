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

    # save clobbered registers
    addi    sp, sp, -16
    sw      t0, 12(sp)
    sw      t1, 8(sp)

    # do a thing
    li      t0, 'A'
    li      t1, 0x10000000
    sb      t0, 0(t1)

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
    # restore clobbered registers
    lw      t0, 12(sp)
    lw      t1, 8(sp)
    addi    sp, sp, 16

    # restore unprivileged sp and keep kernel sp in mscratch
    csrrw   sp, mscratch, sp

    mret

.Ltrap_handler_exit_to_M:
    # restore clobbered registers
    lw      t0, 12(sp)
    lw      t1, 8(sp)
    addi    sp, sp, 16

    mret

main:
    li      t0, 'B'
    li      t1, 0x10000000
    sb      t0, 0(t1)

    ecall

    # relies on t1 being intact after ecall
    li      t0, 'C'
    sb      t0, 0(t1)

    li      t0, 0x5555
    li      t1, 0x00100000
    sw      t0, 0(t1)

    ret
    

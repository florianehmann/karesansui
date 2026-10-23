.section .text.init
    .globl _start
_start:
    la   sp, __stack_top

    la   t0, __bss_start
    la   t1, __bss_end
1:
    bgeu t0, t1, 2f
    sw   zero, 0(t0)
    addi t0, t0, 4
    j    1b
2:
    call set_up_handler
    call main

3:  j    3b

set_up_handler:
    la   t0, trap_handler       # address of trap handler
    csrw mtvec, t0              # writes t0 into CSR mtvec
    ret

# align to 4 bytes because low two bits of mtvec are mode field
.balign 4
trap_handler:
    li   t0, 'A'
    li   t1, 0x10000000
    sb   t0, 0(t1)

    # advance mepc to point to instruction after trap origin
    csrr t0, mepc
    addi t0, t0, 4
    csrw mepc, t0

    mret

main:
    li   t0, 'B'
    li   t1, 0x10000000
    sb   t0, 0(t1)

    ecall

    li   t0, 0x5555
    li   t1, 0x00100000
    sw   t0, 0(t1)

    ret
    

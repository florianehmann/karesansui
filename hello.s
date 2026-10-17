.section .text
    .globl _start
_start:
    la   sp, _stack_top     # not needed for this program
    li   t0, 0x10000000     # UART base
    la   t1, msg
1:
    lbu  t2, 0(t1)
    beqz t2, 2f
    sb   t2, 0(t0)
    addi t1, t1, 1
    j    1b
2:
    li   t0, 0x100000       # test device
    li   t1, 0x5555         # "pass" -> exit qemu
    sw   t1, 0(t0)
3:
    j    3b

.section .rodata
msg: .asciz "hello from rv32i\n"


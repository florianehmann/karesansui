# Hello world

# UART device
.equ UART_BASE, 0x10000000
.equ UART_THR,  0           # Transmit Hold Register

# TEST device
.equ TEST_BASE, 0x100000
.equ TEST_PASS, 0x5555

.section .text
    .globl _start
_start:
    la   sp, _stack_top     # not needed for this program
    li   t0, UART_BASE      # UART base
    la   t1, msg
1:
    # lbu x_dest, offset(x_source)
    # load byte at address in t1 into t2 and zero fill (unsigned)
    lbu  t2, 0(t1)

    # branch forward to label 2 if contents of t2 are zero
    # pseudo instruction for
    # beq t2, x0, 2f
    beqz t2, 2f

    # store character to UART address
    # sb x_source, offset(base_address_register)
    sb   t2, UART_THR(t0)

    # increment loop pointer t1
    addi t1, t1, 1

    # jump back to beginning of loop
    # pseudo instruction for
    # jal x0, 1b
    # which saves a return address to x0, i.e., discards it
    j    1b
2:
    li   t0, TEST_BASE
    li   t1, TEST_PASS
    sw   t1, 0(t0)
3:
    j    3b

.section .rodata
msg: .asciz "hello from rv32i\n"


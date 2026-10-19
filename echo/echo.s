# UART echo test

# UART device
.equ UART_BASE, 0x10000000
.equ UART_RHR,  0           # Receive Hold Register
.equ UART_THR,  0           # Transmit Hold Register
.equ UART_LSR,  5           # Line Status Register

# flags in the LSR
# signalling the RHR contains a byte that is waiting to be read
.equ UART_LSR_DATA_READY,   (1<<0)
# signalling the THR is empty and can be written to
.equ UART_LSR_THR_EMPTY,    (1<<5)

# TEST device
.equ TEST_BASE, 0x100000
.equ TEST_PASS, 0x5555

# control characters
.equ NL, '\n'
.equ CR, '\r'

.macro UART_WAIT_TX_READY base, scratch
.Lwait_tx_ready\@:
    lbu  \scratch, UART_LSR(\base)
    andi \scratch, \scratch, UART_LSR_THR_EMPTY
    beqz \scratch, .Lwait_tx_ready\@
.endm

.section .text
    .globl _start
_start:
    la   sp, _stack_top
    call banner
    call echo_loop
    j    exit

# print welcome banner
banner:
    li   t0, UART_BASE
    la   t1, banner_msg
1:
    UART_WAIT_TX_READY t0, t2
    lbu  t2, 0(t1)
    beqz t2, 2f
    sb   t2, UART_THR(t0)
    addi t1, t1, 1
    j    1b
2:
    ret

# wait for character received and echo it back
echo_loop:
    li   t0, UART_BASE
    li   t2, NL
    li   t3, CR
.Lecho_loop_check_data_ready:
    lbu  t1, UART_LSR(t0)
    andi t1, t1, UART_LSR_DATA_READY
    beqz t1, .Lecho_loop_check_data_ready

    # return on NL and CR
    lbu  t1, UART_RHR(t0)
    beq  t1, t2, .Lecho_loop_exit_subroutine
    beq  t1, t3, .Lecho_loop_exit_subroutine

    UART_WAIT_TX_READY t0, t4

    # transmit character
    sb   t1, UART_THR(t0)

    j    .Lecho_loop_check_data_ready

.Lecho_loop_exit_subroutine:
    # print NL on return
    li   t1, NL
    UART_WAIT_TX_READY t0, t4
    sb   t1, UART_THR(t0)

    ret

# exit qemu
exit:
    li   t0, TEST_BASE
    li   t1, TEST_PASS
    sw   t1, 0(t0)
1:
    j    1b

.section .rodata
banner_msg: .asciz "UART echo test\n"


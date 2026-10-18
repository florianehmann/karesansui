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
    
    # TODO: make this a macro
_check_thr_empty:
    lbu  t2, UART_LSR(t0)
    andi t2, t2, UART_LSR_THR_EMPTY
    beqz t2, _check_thr_empty
_transmit_char:
    lbu  t2, 0(t1)
    beqz t2, 1f
    sb   t2, UART_THR(t0)
    addi t1, t1, 1
    j    _check_thr_empty
1:
    ret

# wait for character received and echo it back
echo_loop:
    li   t0, UART_BASE
    li   t2, NL
    li   t3, CR
_check_data_ready:
    lbu  t1, UART_LSR(t0)
    andi t1, t1, UART_LSR_DATA_READY
    beqz t1, _check_data_ready

    # return on NL and CR
    lbu  t1, UART_RHR(t0)
    beq  t1, t2, _exit_subroutine
    beq  t1, t3, _exit_subroutine

_wait_tx_ready:
    lbu  t4, UART_LSR(t0)
    andi t4, t4, UART_LSR_THR_EMPTY
    beqz t4, _wait_tx_ready

    # transmit character
    sb   t1, UART_THR(t0)

    j    _check_data_ready

_exit_subroutine:
    # print NL on return
    li   t1, NL
_wait_tx_ready_again:
    lbu  t4, UART_LSR(t0)
    andi t4, t4, UART_LSR_THR_EMPTY
    beqz t4, _wait_tx_ready_again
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


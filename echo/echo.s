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

# Transmit a character via the UART
#
# Arguments
# a0: Character to be transmitted
# 
# Clobbers: t0, t1
UART_putc:
    li   t0, UART_BASE
    UART_WAIT_TX_READY t0, t1
    sb   a0, UART_THR(t0)
    ret

# Print welcome banner
banner:
    # push caller state on stack
    addi sp, sp, -16
    sw   ra, 12(sp)
    sw   s0, 8(sp)

    la   s0, banner_msg
1:
    lbu  a0, 0(s0)
    beqz a0, 2f
    call UART_putc
    addi s0, s0, 1
    j    1b
2:
    # pull caller state from stack
    lw   ra, 12(sp)
    lw   s0, 8(sp)
    addi sp, sp, 16

    ret

# Wait for character received and echo it back
echo_loop:
    # push caller state on stack
    addi sp, sp, -16
    sw   ra, 12(sp)
    sw   s0, 8(sp)
    sw   s1, 4(sp)
    sw   s2, 0(sp)


    li   t0, UART_BASE
    li   s1, NL
    li   s2, CR
.Lecho_loop_check_data_ready:
    lbu  t1, UART_LSR(t0)
    andi t1, t1, UART_LSR_DATA_READY
    beqz t1, .Lecho_loop_check_data_ready

    lbu  a0, UART_RHR(t0)

    # return on NL and CR
    beq  a0, s1, .Lecho_loop_exit_subroutine
    beq  a0, s2, .Lecho_loop_exit_subroutine
    
    call UART_putc

    j    .Lecho_loop_check_data_ready

.Lecho_loop_exit_subroutine:
    # print NL on return
    li   a0, NL
    call UART_putc

    # pull caller state from stack
    lw   ra, 12(sp)
    lw   s0, 8(sp)
    lw   s1, 4(sp)
    lw   s2, 0(sp)
    addi sp, sp, 16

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


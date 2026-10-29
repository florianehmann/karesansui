#include "uart.h"
#include <stdint.h>

#define UART0               ((volatile uint8_t *) 0x10000000u)

#define Reg(reg)            ((volatile uint8_t *)(UART0 + (reg)))
#define ReadReg(reg)        (*(Reg(reg)))
#define WriteReg(reg, v)    (*(Reg(reg)) = (v))

#define RHR                 0
#define THR                 0
#define LSR                 5
#define LSR_RX_READY        (1 << 0)
#define LSR_TX_IDLE         (1 << 5)

void putc(char c) {
    while ((ReadReg(LSR) & LSR_TX_IDLE) == 0) ;
    WriteReg(THR, c);
}

char getc() {
    while ((ReadReg(LSR) & LSR_RX_READY) == 0) ;
    return ReadReg(RHR);
}

void puts(const char *s) {
    while (*s) putc(*s++);
}


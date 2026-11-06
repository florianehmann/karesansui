#include "uart.h"

#define UART0               ((volatile uint8_t *) 0x10000000u)

#define Reg(reg)            ((volatile uint8_t *)(UART0 + (reg)))
#define ReadReg(reg)        (*(Reg(reg)))
#define WriteReg(reg, v)    (*(Reg(reg)) = (v))

#define RHR                 0
#define THR                 0
#define LSR                 5
#define LSR_RX_READY        (1 << 0)
#define LSR_TX_IDLE         (1 << 5)

static const char digits[] = "0123456789abcdef";

void
printint(uint32_t number, int base, int is_signed)
{
    int negative = 0;
    uint32_t x;
    if (is_signed && ((int32_t) number < 0)) {
        x = -number;
        negative = 1;
    } else {
        x = number;
    }

    int i = 0;
    char buf[32];
    do {
        buf[i++] = digits[x % base];
    } while ((x /= base) != 0);

    if (negative)
        putc('-');

    while (i > 0)
        putc(buf[--i]);
}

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


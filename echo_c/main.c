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

#define SIFIVE_TEST         ((volatile uint32_t *) 0x00100000u)
#define SIFIVE_TEST_POFF    0x5555

static void putc(char c) {
    while ((ReadReg(LSR) & LSR_TX_IDLE) == 0) ;
    WriteReg(THR, c);
}

static char getc() {
    while ((ReadReg(LSR) & LSR_RX_READY) == 0) ;
    return ReadReg(RHR);
}

static void puts(const char *s) {
    while (*s) putc(*s++);
}

static void poweroff(void) { *SIFIVE_TEST = SIFIVE_TEST_POFF; }

void echo() {
    while (1) {
        char c = getc();
        switch (c) {
            case '\x7f':
            case '\b':
                puts("\b \b");
                break;
            case '\r':
                putc('\n');
                return;
            default:
                putc(c);
        }
    }
}

int main(void) {
    puts("Hello from RV32I C!\n");
    echo();
    poweroff();
    return 0;
}

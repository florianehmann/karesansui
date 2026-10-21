#include <stdint.h>

#define UART                ((volatile uint8_t  *) 0x10000000u)

#define UART_RHR            0
#define UART_THR            0
#define UART_LSR            5

#define UART_LSR_THR_EMPTY  (1 << 5)

#define SIFIVE_TEST         ((volatile uint32_t *) 0x00100000u)
#define SIFIVE_TEST_POFF    0x5555

static void putc(char c) {
    while (!(*(UART + UART_LSR) & UART_LSR_THR_EMPTY)) {}
    *(UART + UART_THR) = (uint8_t) c;
}

static void puts(const char *s) {
    while (*s) putc(*s++);
}

static void poweroff(void) { *SIFIVE_TEST = SIFIVE_TEST_POFF; }

int main(void) {
    puts("Hello from RV32I C!\n");
    poweroff();
    return 0;
}

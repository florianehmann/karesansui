#include "printk.h"
#include "riscv.h"
#include "uart.h"

static const char digits[] = "0123456789abcdef";

void
printint(uint32_t number, uint32_t base, int is_signed)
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
        uart_putc('-');

    while (i > 0)
        uart_putc(buf[--i]);
}

void
panic(const char *msg)
{
    disable_interrupts();
    uart_putc('\n');
    uart_puts("scause = 0x");
    printint(r_scause(), 16, 0);
    uart_puts(", sepc = 0x");
    printint(r_sepc(), 16, 0);
    uart_puts(", stval = 0x");
    printint(r_stval(), 16, 0);
    uart_puts("\n");
    uart_puts("panic: ");
    uart_puts(msg);
    uart_putc('\n');

    // exit emulator
    *((volatile uint32_t *) 0x00100000) = 0x3333 | (1 << 16);
    while (1) { asm volatile("wfi"); }
}


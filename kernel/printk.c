#include "printk.h"
#include "riscv.h"
#include "uart.h"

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

void
panic(const char *msg)
{
    w_sstatus(r_sstatus() & ~MSTATUS_MIE);
    disable_interrupts();
    putc('\n');
    puts("scause = 0x");
    printint(r_scause(), 16, 0);
    puts(", sepc = 0x");
    printint(r_sepc(), 16, 0);
    puts(", stval = 0x");
    printint(r_stval(), 16, 0);
    puts("\n");
    puts("panic: ");
    puts(msg);
    putc('\n');

    // exit emulator
    *((volatile uint32_t *) 0x00100000) = 0x3333 | (1 << 16);
    while (1) { asm volatile("wfi"); }
}


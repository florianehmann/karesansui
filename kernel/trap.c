#include "trap.h"
#include "riscv.h"
#include "uart.h"

static const char digits[] = "0123456789abcdef";

static void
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

uint32_t trap_handler(void) {
    puts("Entered M-mode trap handler\n");

    puts("\tmcause = 0x");
    printint(r_mcause(), 16, 0);
    putc('\n');
    puts("\tmepc   = 0x");
    printint(r_mepc(), 16, 0);
    putc('\n');

    // TODO: handle cause appropriately
    // NEXT TODO: handle illegal instruction cause

    // advance mepc to point to instruction after trap origin
    // TODO only do this for exceptions, not for interrupts
    // TODO treat compressed instructions
    w_mepc(r_mepc() + 4);
    
    // read which mode we return to. for now just pass this back to assembly to
    // determine correct handler exit leg
    uint32_t return_mode = r_mstatus() & MSTATUS_MPP_MASK;
    return return_mode;
}

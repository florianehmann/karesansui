#include <stdint.h>
#include "uart.h"
#include "riscv.h"

static void
timer_init(void)
{
    // TODO read hartid from register
    // TODO find better place for platform constants
    // TODO define register offset constants
    MTIMECMP(0) = MTIME + 10000000;     // 10 MHz tick rate on qemu virt
    w_mie(r_mie() | (1 << 7));          // MTIE
    w_mstatus(r_mstatus() | (1 << 3));  // MIE
}

int main(void) {
    puts("Initializing timer\n");    
    timer_init();

    asm volatile("ecall" ::: "memory");

    while (1) {}

    // hacky exit
    puts("Requesting exit\n");
    *((volatile uint16_t *) 0x00100000) = 0x5555;
    return 0;
}

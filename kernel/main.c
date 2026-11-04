#include <stdint.h>
#include "uart.h"
#include "riscv.h"

static void
timer_init(void)
{
    // TODO find better place for platform constants
    //      or better yet, read from devicetree
    MTIMECMP(r_mhartid()) = MTIME + 10000000;     // 10 MHz tick rate on qemu virt
    w_mie(r_mie() | MIE_MTIE);
    w_mstatus(r_mstatus() | MSTATUS_MIE);
}

static void
start_dummy_process(void)
{
    // NEXT TODO: start dummy process a
}

int main(void) {
    puts("Initializing timer\n");    
    timer_init();

    ecall();

    while (1) {}

    // hacky exit
    puts("Requesting exit\n");
    *((volatile uint16_t *) 0x00100000) = 0x5555;
    return 0;
}

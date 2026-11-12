#include <stdint.h>
#include "printk.h"
#include "proc.h"
#include "uart.h"
#include "riscv.h"

static void
timer_init(void)
{
    // TODO find better place for platform constants
    //      or better yet, read from devicetree
    MTIMECMP(r_mhartid()) = r_mtime() + 10000000;     // 10 MHz tick rate on qemu virt
    w_mie(r_mie() | MIE_MTIE);
}

int main(void) {
    setup_dummy_processes();
    puts("Initializing timer\n");    
    timer_init();
    
    while (1) { scheduler(); }
}

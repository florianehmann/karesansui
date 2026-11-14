#include <stdint.h>
#include "printk.h"
#include "proc.h"
#include "uart.h"
#include "riscv.h"

static void
timer_init(void)
{
    MTIMECMP(r_mhartid()) = r_mtime();
    w_mie(r_mie() | MIE_MTIE);
}

int main(void) {
    setup_dummy_processes();
    timer_init();
    scheduler();
}

#include <stdint.h>
#include "printk.h"
#include "proc.h"
#include "uart.h"
#include "riscv.h"

static void
timer_init(void)
{
    MTIMECMP(get_hart_id()) = r_mtime();
    w_sie(r_sie() | MIE_MTIE);
}

int main(void) {
    setup_dummy_processes();
    timer_init();
    scheduler();
}

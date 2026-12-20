#include <stdint.h>
#include "proc.h"
#include "riscv.h"
#include "sbi.h"

static void
timer_init(void)
{
    sbi_set_timer(r_time());
    w_sie(r_sie() | SIE_STIE);
}

int main(void) { // NOLINT(misc-use-internal-linkage), called from assembly
    setup_dummy_processes();
    timer_init();
    scheduler();
}

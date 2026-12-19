#include <stdint.h>
#include "proc.h"
#include "riscv.h"

static void
timer_init(void)
{
    MTIMECMP(get_hart_id()) = r_mtime();
    w_sie(r_sie() | SIE_STIE);
}

int main(void) { // NOLINT(misc-use-internal-linkage), called from assembly
    setup_dummy_processes();
    timer_init();
    scheduler();
}

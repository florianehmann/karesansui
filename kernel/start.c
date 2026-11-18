#include "start.h"
#include "riscv.h"

#define ADDR_TOP ((1ull << 32) - 1)

void
start(void)
{
    // give all privelege modes access to all physical memory
    w_pmpaddr0(ADDR_TOP);
    w_pmpcfg0(0xf);
}

#include "proc.h"
#include "uart.h"

#define NTASK 2 // fixed for now

struct hart hart_state;

static uint8_t stacks[NTASK][1024];

static void
setup_dummy_processes(void)
{
    struct proc dummy_a = {
        .pid = 2,
        .state = RUNNABLE,
        .name = "ProcA",
    };
    dummy_a.trapframe.user_pc = (uint32_t) &dummy_a;
}

static void
dummy_a(void)
{
    while (1) {
        puts("A\n");
    }
}

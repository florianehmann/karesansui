#include "proc.h"
#include "uart.h"

#define NTASK               2       // fixed for now
#define PROC_STACK_SIZE     1024

struct hart hart_state;

static uint8_t stacks[NTASK][PROC_STACK_SIZE];

struct proc procs[NTASK];

static void
setup_dummy_processes(void)
{
    struct proc dummy_a = {
        .pid = 2,
        .state = RUNNABLE,
        .name = "ProcA",
    };
    dummy_a.context.ra = (uint32_t) &dummy_a;
    dummy_a.context.sp = (uint32_t) &stacks[0] + PROC_STACK_SIZE;

    struct proc dummy_b = {
        .pid = 3,
        .state = RUNNABLE,
        .name = "ProcB",
    };
    dummy_b.context.ra = (uint32_t) &dummy_b;
    dummy_b.context.sp = (uint32_t) &stacks[1] + PROC_STACK_SIZE;

    procs[0] = dummy_a;
    procs[1] = dummy_b;
}

static void
dummy_a(void)
{
    while (1) {
        puts("A\n");
    }
}

static void
dummy_b(void)
{
    while (1) {
        puts("B\n");
    }
}


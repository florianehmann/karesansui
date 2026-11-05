#include "proc.h"
#include "uart.h"

#define NTASK               2       // fixed for now
#define PROC_STACK_SIZE     1024

struct hart hart_state;

static uint8_t stacks[NTASK][PROC_STACK_SIZE] __attribute__((aligned(16)));

struct proc procs[NTASK];

static void dummy_a(void);
static void dummy_b(void);

// Look for an UNUSED entry in the process table, init state and return.
// If there are no free slots, return 0.
// This avoids dependency on memcpy when initializing process structs directly.
static struct proc *
allocproc(void)
{
    struct proc *p;
    for (p = procs; p < &procs[NTASK]; p++) {
        if (p->state == UNUSED) {
            break;
        }
    }

    // no free slot found
    if (p >= &procs[NTASK]) {
        return 0;
    }

    p->pid = 2; // TODO allocate
    p->state = USED;

    // Set up context to start the process
    memset(&p->context, 0, sizeof(p->context));

    return p;
}

void
setup_dummy_processes(void)
{
    struct proc *dummy_a_proc = allocproc();
    dummy_a_proc->state = RUNNABLE;
    dummy_a_proc->context.ra = (uint32_t) &dummy_a;
    dummy_a_proc->context.sp = (uint32_t) &stacks[0] + PROC_STACK_SIZE;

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

void
scheduler(void)
{
    
}


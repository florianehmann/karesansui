#include "proc.h"
#include "printk.h"
#include "riscv.h"
#include "string.h"
#include "trap.h"
#include "uart.h"

#define NTASK               2       // fixed for now
#define PROC_STACK_SIZE     1024

struct hart hart_state;

static uint8_t stacks[NTASK][PROC_STACK_SIZE] __attribute__((aligned(16)));

struct proc procs[NTASK];

static void dummy_a(void);
static void dummy_b(void);

struct proc *
get_active_process(void)
{
    return hart_state.proc; 
}

static unsigned int
allocpid(void)
{
    static unsigned int next_pid = 1;
    return ++next_pid; 
}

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

    p->pid = allocpid();
    p->state = USED;
    p->sleep_channel = 0;

    // Set up context to start the process
    memset(&p->context, 0, sizeof(p->context));

    return p;
}

void
setup_dummy_processes(void)
{
    struct proc *dummy_a_proc = allocproc();
    if (dummy_a_proc == 0)
        panic("Failed to allocate process A");
    dummy_a_proc->state = RUNNABLE;
    dummy_a_proc->context.ra = (uint32_t) &dummy_a;
    dummy_a_proc->context.sp = (uint32_t) &stacks[0] + PROC_STACK_SIZE;

    struct proc *dummy_b_proc = allocproc();
    if (dummy_b_proc == 0)
        panic("Failed to allocate process B");
    dummy_b_proc->state = RUNNABLE;
    dummy_b_proc->context.ra = (uint32_t) &dummy_b;
    dummy_b_proc->context.sp = (uint32_t) &stacks[1] + PROC_STACK_SIZE;
}

static void
dummy_a(void)
{
    enable_interrupts();
    register_sleep((void *) &tick_counter);
    uint64_t last_print = 0;
    uint64_t current_time = 0;
    while (1) {
        current_time = r_mtime();
        if (current_time - last_print > 1000000) {
            putc('A');
            last_print = current_time;
            sleep();
        }
    }
}

static void
dummy_b(void)
{
    w_mstatus(r_mstatus() | MSTATUS_MIE);
    uint64_t last_print = 0;
    uint64_t current_time = 0;
    while (1) {
        current_time = r_mtime();
        if (current_time - last_print > 1000000) {
            putc('B');
            last_print = current_time;
        }
    }
}

void
scheduler(void)
{
    ASSERT(!interrupts_enabled());
    struct proc *p;
    for (unsigned int i = 0; i < NTASK; i++) {
        p = &procs[i];
        if (p->state != RUNNABLE) {
            continue;
        }
        
        hart_state.proc = p;
        p->state = RUNNING;
        swtch(&hart_state.context, &p->context);
        ASSERT(!interrupts_enabled());
        hart_state.proc = 0;
    }
}

void
yield(void)
{
    ASSERT(!interrupts_enabled());
    ASSERT(hart_state.proc != 0);
    struct proc *p = hart_state.proc;
    p->state = RUNNABLE;
    swtch(&p->context, &hart_state.context);
}

void
sleep()
{
    struct proc *p = get_active_process();
    if (p->sleep_channel != 0) {
        disable_interrupts();
        p->state = SLEEPING;
        switch_to_scheduler();
        enable_interrupts();
    }
}

// NEXT: TODO wakup

void
register_sleep(void *channel)
{
    ASSERT(channel != 0);
    struct proc *p = get_active_process();
    p->sleep_channel = channel;
}

void
switch_to_scheduler()
{
    ASSERT(!interrupts_enabled());
    struct proc *p = get_active_process();
    ASSERT(p->state != RUNNING);
    swtch(&p->context, &hart_state.context);
}

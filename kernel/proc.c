#include "proc.h"
#include "printk.h"
#include "riscv.h"
#include "string.h"
#include "syscall.h"
#include "trap.h"
#include "uart.h"

#define NTASK               3       // fixed for now
#define PROC_STACK_SIZE     1024

struct hart hart_state;

static uint8_t stacks[NTASK][PROC_STACK_SIZE] __attribute__((aligned(16)));
static uint8_t user_stacks[NTASK][PROC_STACK_SIZE] __attribute__((aligned(16)));

struct proc procs[NTASK];

static void dummy_a(void);
static void dummy_b(void);
static void dummy_c(void);

struct proc *
get_active_process(void)
{
    return hart_state.proc; 
}

static unsigned int
allocpid(void)
{
    static unsigned int next_pid = 0;
    return ++next_pid; 
}

// Look for an UNUSED entry in the process table, init state and return.
// If there are no free slots, return 0.
// This avoids dependency on memcpy when initializing process structs directly.
static struct proc *
allocproc(void)
{
    struct proc *p;
    uint32_t slot = 0;
    for (slot = 0; slot < NTASK; slot++) {
        p = &procs[slot];
        if (p->state == UNUSED) {
            break;
        }
    }

    // no free slot found
    if (slot == NTASK) {
        return 0;
    }

    p->pid = allocpid();
    p->state = USED;
    p->sleep_channel = 0;
    // add size because stack grows down
    p->kstack = (uint32_t) &stacks[slot] + PROC_STACK_SIZE;
    p->trapframe.sp = (uint32_t) &user_stacks[slot] + PROC_STACK_SIZE;

    // set up context to start the process
    memset(&p->context, 0, sizeof(p->context));
    p->context.sp = p->kstack;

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

    struct proc *dummy_b_proc = allocproc();
    if (dummy_b_proc == 0)
        panic("Failed to allocate process B");
    dummy_b_proc->state = RUNNABLE;
    dummy_b_proc->context.ra = (uint32_t) &dummy_b;

    struct proc *dummy_c_proc = allocproc();
    if (dummy_c_proc == 0)
        panic("Failed to allocate process C");
    dummy_c_proc->state = RUNNABLE;
    dummy_c_proc->trapframe.user_pc = (uint32_t) &dummy_c;
    dummy_c_proc->context.ra = (uint32_t) &forkret;
}

static void
dummy_a(void)
{
    enable_interrupts();
    uint64_t last_print = 0;
    uint64_t current_time = 0;
    while (1) {
        current_time = r_mtime();
        if (current_time - last_print > 1000000) {
            putc('A');
            last_print = current_time;
            register_sleep((void *) &tick_counter);
            sleep();
        }
    }
}

static void
dummy_b(void)
{
    enable_interrupts();
    uint64_t last_print = 0;
    uint64_t current_time = 0;
    while (1) {
        current_time = r_mtime();
        if (current_time - last_print > 1000000) {
            putc('B');
            last_print = current_time;
            register_sleep((void *) &tick_counter);
            sleep();
        }
    }
}

static void
dummy_c(void)
{
    while (1) {
        // registers for syscalls
        register uint32_t a7 asm("a7");
        register uint32_t a0 asm("a0");


        // syscall for getting pid
        a0 = -1;
        a7 = SYS_GETPID;
        asm volatile("ecall" : "+r"(a0) : "r"(a7) : "memory");
        uint32_t pid = a0;

        // print message from process

        char *msg = "Process C running.\n";

        // syscall for printing message
        a0 = (uint32_t) msg;
        a7 = SYS_PUTS;
        asm volatile("ecall" : "+r"(a0) : "r"(a7) : "memory");

        // TODO do this without calling kernel function
        printint(pid, 10, 0);
    }
}

void
scheduler(void)
{
    ASSERT(!interrupts_enabled());
    for (;;) {
        int found_runnable_proc = 0;
        struct proc *p;
        for (unsigned int i = 0; i < NTASK; i++) {
            p = &procs[i];
            if (p->state != RUNNABLE) {
                continue;
            }
            found_runnable_proc = 1;
            
            hart_state.proc = p;
            p->state = RUNNING;
            swtch(&hart_state.context, &p->context);
            ASSERT(!interrupts_enabled());
            hart_state.proc = 0;
        }

        if (!found_runnable_proc) {
            // if all processes are sleeping, scheduler waits for interrupts
            // before trying to schedule jobs again
            asm volatile("wfi");

            // we need to briefly turn interrupts on to allow the tick handler
            // to run, otherwise sleeping processes won't be woken up
            enable_interrupts();
            disable_interrupts();
        }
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
    // TODO: only turn interrupts back on when they were on previously
    //       xv6 handles this with its intena
    disable_interrupts();
    struct proc *p = get_active_process();
    if (p->sleep_channel != 0) {
        p->state = SLEEPING;
        switch_to_scheduler();
    }
    enable_interrupts();
}

void
wakeup(void *channel)
{
    struct proc *p;
    for (p = procs; p < &procs[NTASK]; p++) {
        if (p->sleep_channel == channel) {
            // signal that the wakeup happened
            // can happen before the process has actually gone to sleep
            p->sleep_channel = 0;

            if (p->state == SLEEPING) {
                p->state = RUNNABLE;
            }
        }
    }
}

void
register_sleep(void *channel)
{
    ASSERT(channel != 0);
    struct proc *p = get_active_process();
    p->sleep_channel = channel;
}

// fork child's first scheduling by scheduler swtches to forkret
void
forkret(void)
{
    prepare_return();
    userret();
}

void
switch_to_scheduler()
{
    ASSERT(!interrupts_enabled());
    struct proc *p = get_active_process();
    ASSERT(p->state != RUNNING);
    swtch(&p->context, &hart_state.context);
}

#include "trap.h"
#include "printk.h"
#include "proc.h"
#include "riscv.h"
#include "syscall.h"
#include "uart.h"

volatile uint32_t tick_counter = 0;
uint32_t
trap_handler(void)
{
    ASSERT(!interrupts_enabled());
    uint32_t scause = r_scause();
    uint32_t interrupt = scause >> 31;
    uint32_t exception_code = scause & MCAUSE_EXC_CODE_MASK;
    if (!interrupt) {
        switch (exception_code) {
            case CAUSE_ILLEGAL_INSTR:
                panic("Illegal instruction");
                break;
            case CAUSE_ECALL_FROM_M:
                break;
            default: break;
        }
    } else {
        handle_device_interrupt();

        uint32_t sstatus = r_sstatus();
        uint32_t sepc = r_sepc();
        if (hart_state.proc != 0) {
            yield();
        }
        w_sstatus(sstatus);
        w_sepc(sepc);
    }

    // advance sepc to point to instruction after trap origin
    // TODO treat compressed instructions
    if (!interrupt)
        w_sepc(r_sepc() + 4);
    
    // read which mode we return to. for now just pass this back to assembly to
    // determine correct handler exit leg
    uint32_t return_mode = r_sstatus() & MSTATUS_MPP_MASK;
    return return_mode;
}

void
user_trap_handler(void)
{
    ASSERT(!interrupts_enabled());
    uint32_t scause = r_scause();
    uint32_t interrupt = scause >> 31;
    uint32_t exception_code = scause & MCAUSE_EXC_CODE_MASK;
    enum interrupting_device interrupting_device = INT_DEV_UNKNOWN;
    if (!interrupt) {
        switch (exception_code) {
            case CAUSE_ECALL_FROM_U:
                get_active_process()->trapframe.user_pc += 4;
                enable_interrupts();
                syscall();
                disable_interrupts();
                break;
            case CAUSE_ILLEGAL_INSTR:
                panic("Illegal instruction");
                break;
            default:
                panic("Unhandled exception in user trap handler");
        }
    } else {
        interrupting_device = handle_device_interrupt();
        if (interrupting_device == INT_DEV_UNKNOWN)
            panic("Unknown device interrupting");
    }

    if (interrupting_device == INT_DEV_TIMER)
        yield();

    prepare_return();
}

// set up trapframe and register to prepare return to user mode
void
prepare_return(void)
{
    ASSERT(!interrupts_enabled());

    struct proc *p = get_active_process();

    // prepare trapframe for handling in kernel
    p->trapframe.kernel_sp = p->kstack;     // clear the kernel stack
    p->trapframe.kernel_tp = get_hart_id();

    // set privilege mode to user
    uint32_t sstatus = r_sstatus();
    sstatus &= ~MSTATUS_MPP_MASK;   // clear MPP (to 0 for user mode)
    sstatus |= MSTATUS_MPP_U;       // unnecessary but clear
                                    // (compiler will optimize anyway)
    sstatus |= MSTATUS_MPIE;        // enable interrupts after return
    w_sstatus(sstatus);

    // prepare registers for entry in trap handler
    w_sepc(p->trapframe.user_pc);
    w_sscratch((uint32_t) &p->trapframe);
}

enum interrupting_device
handle_device_interrupt(void)
{
    uint32_t scause = r_scause();
    ASSERT((scause >> 31) > 0);  // must be an interrupt
    uint32_t exception_code = scause & MCAUSE_EXC_CODE_MASK;

    if (exception_code == CAUSE_TIMER) {
        handle_timer_interrupt();
        return INT_DEV_TIMER;
    } else {
        return INT_DEV_UNKNOWN;
    }
}

void
handle_timer_interrupt(void)
{
    putc('.');
    tick_counter++;
    wakeup((void *) &tick_counter);
    // TODO robust write of mtimecmp
    // TODO find better place for timer constant
    MTIMECMP(0) = r_mtime() + 10000000;
}

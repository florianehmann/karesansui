#include "trap.h"
#include "printk.h"
#include "proc.h"
#include "riscv.h"
#include "uart.h"

volatile uint32_t tick_counter = 0;
uint32_t
trap_handler(void)
{
    ASSERT(!interrupts_enabled());
    uint32_t mcause = r_mcause();
    uint32_t interrupt = mcause >> 31;
    uint32_t exception_code = mcause & 0x7fffffff;
    if (!interrupt) {
        switch (exception_code) {
            case CAUSE_ILLEGAL_INSTR:
                // exit virt machine for now
                *((volatile uint16_t *) 0x00100000) = 0x5555;
                for (;;) {}
                break;
            case CAUSE_ECALL_FROM_M:
                break;
            default: break;
        }
    } else {
        switch (exception_code) {
            case CAUSE_TIMER: {
                // TODO robust write of mtimecmp
                MTIMECMP(0) = r_mtime() + 10000000;
                putc('.');
                uint32_t mstatus = r_mstatus();
                uint32_t mepc = r_mepc();
                tick_counter++;
                wakeup((void *) &tick_counter);
                if (hart_state.proc != 0) {
                    yield();
                }
                w_mstatus(mstatus);
                w_mepc(mepc);
                break;
            }
            default: break;
        }
    }

    // advance mepc to point to instruction after trap origin
    // TODO treat compressed instructions
    if (!interrupt)
        w_mepc(r_mepc() + 4);
    
    // read which mode we return to. for now just pass this back to assembly to
    // determine correct handler exit leg
    uint32_t return_mode = r_mstatus() & MSTATUS_MPP_MASK;
    return return_mode;
}

// set up register to prepare return to user mode
void
prepare_return(void)
{
    // TODO turn off interrupts and switch to a U-mode trap handler

    // set privilege mode to user
    uint32_t mstatus = r_mstatus();
    mstatus &= ~MSTATUS_MPP_MASK; // clear MPP (to 0 for user mode)
    mstatus |= MSTATUS_MPP_U; // unnecessary but clear (compiler will optimize anyway)
    mstatus |= MSTATUS_MPIE; // enable interrupts after return
    w_mstatus(mstatus);
}

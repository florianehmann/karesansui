#include "trap.h"
#include "riscv.h"
#include "uart.h"

uint32_t trap_handler(void) {
    puts("Entered M-mode trap handler\n");

    puts("\tmepc   = 0x");
    printint(r_mepc(), 16, 0);
    putc('\n');
    puts("\tmcause = 0x");
    uint32_t mcause = r_mcause();
    uint32_t interrupt = mcause >> 31;
    uint32_t exception_code = mcause & 0x7fffffff;
    printint(r_mcause(), 16, 0);
    if (!interrupt) {
        puts(" (");
        switch (exception_code) {
            case CAUSE_ILLEGAL_INSTR:
                puts("Illegal instruction");
                break;
            case CAUSE_ECALL_FROM_M:
                puts("Environment call from M-mode");
                break;
            default:
                puts("not explicitly handled");
        }
        puts(")\n");
    } else {
        puts(" (");
        switch (exception_code) {
            case CAUSE_TIMER:
                puts("Timer");
                MTIMECMP(0) += 10000000;
                break;
            default:
                puts("not explicitly handled");
        }
        puts(")\n");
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

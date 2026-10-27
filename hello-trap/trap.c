#include "trap.h"
#include "riscv.h"
#include "uart.h"

void trap_handler(void) {
    puts("Entered M-mode trap handler\n");

    // advance mepc to point to instruction after trap origin
    // TODO only do this for exceptions, not for interrupts
    // TODO treat compressed instructions
    w_mepc(r_mepc() + 4);
    
    // TODO NEXT: port the mstatus logic from the assembly handler
    //            return flag from C and branch in assembly
}

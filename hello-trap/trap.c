#include "trap.h"
#include "riscv.h"
#include "uart.h"

static void
printint(uint32_t number, int base, int is_signed)
{
  // if number should be interpreted as signed and it's less than zero
  int negative = 0;
  uint32_t x;
  if (is_signed && ((int32_t) number < 0)) {
    x = -number;
    negative = 1;
  } else {
    x = number;
  }

  // NEXT TODO: fill buffer and print
}

uint32_t trap_handler(void) {
    puts("Entered M-mode trap handler\n");

    // advance mepc to point to instruction after trap origin
    // TODO only do this for exceptions, not for interrupts
    // TODO treat compressed instructions
    w_mepc(r_mepc() + 4);
    
    // read which mode we return to. for now just pass this back to assembly to
    // determine correct handler exit leg
    uint32_t return_mode = r_mstatus() & MSTATUS_MPP_MASK;
    return return_mode;
}

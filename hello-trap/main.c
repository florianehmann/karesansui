#include <stdint.h>
#include "uart.h"

int main(void) {
    putc('B');    
    asm volatile("ecall" ::: "memory");
    putc('B');

    // hacky exit
    *((volatile uint16_t *) 0x00100000) = 0x5555;
    return 0;
}

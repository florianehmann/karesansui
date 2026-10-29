#include <stdint.h>
#include "uart.h"

int main(void) {
    puts("Starting kernel\n");    
    asm volatile("ecall" ::: "memory");

    // hacky exit
    puts("Requesting exit\n");
    *((volatile uint16_t *) 0x00100000) = 0x5555;
    return 0;
}

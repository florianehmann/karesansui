#pragma once
#include <stdint.h>

void        uart_putc(char);
char        uart_getc(void);
void        uart_puts(const char *);


#pragma once

#include <stdint.h>

extern volatile uint32_t    tick_counter;
uint32_t                    trap_handler(void);
void                        prepare_return(void);


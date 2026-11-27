#pragma once

#include <stdint.h>

enum interrupting_device { INT_DEV_UNKNOWN, INT_DEV_TIMER };

extern volatile uint32_t    tick_counter;
uint32_t                    trap_handler(void);
void                        user_trap_handler(void);
void                        prepare_return(void);
enum interrupting_device    handle_device_interrupt(void);
void                        handle_timer_interrupt(void);


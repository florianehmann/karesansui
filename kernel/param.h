#pragma once

// TODO: read this from the device tree
#define TIMEBASE    10000000UL // Hz
#define TICK_RATE   100 // Hz
#define TIMER_DELAY (TIMEBASE / TICK_RATE)

#define NTASK               3       // fixed for now
#define PROC_STACK_SIZE     1024


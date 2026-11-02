#include "proc.h"

#define NTASK 16 // fixed for now

struct hart hart_state;

static uint8_t stacks[NTASK][4096];

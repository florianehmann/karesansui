/*
 * Implement SBI call stubs, types, and constants according to the RISC-V Supervisory Binary Specification.
 */

#pragma once
#include <stdint.h>

#define EID_TIME                0x54494d45

#define FID_TIME_SBI_SET_TIMER  0

// sbiret error codes
#define SBI_SUCCESS             0

struct sbiret {
    int32_t error;
    union {
        int32_t value;
        uint32_t uvalue;
    };
};

struct sbiret   sbi_generic(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                            uint32_t, uint32_t, uint32_t);
struct sbiret   sbi_set_timer(uint64_t);


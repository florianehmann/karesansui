#include "sbi.h"

struct sbiret
sbi_generic(
    uint32_t arg0,
    uint32_t arg1,
    uint32_t arg2,
    uint32_t arg3,
    uint32_t arg4,
    uint32_t arg5,
    uint32_t fid,
    uint32_t eid
) {
    register uint32_t a0 asm("a0") = arg0;
    register uint32_t a1 asm("a1") = arg1;
    register uint32_t a2 asm("a2") = arg2;
    register uint32_t a3 asm("a3") = arg3;
    register uint32_t a4 asm("a4") = arg4;
    register uint32_t a5 asm("a5") = arg5;
    register uint32_t a6 asm("a6") = fid;
    register uint32_t a7 asm("a7") = eid;

    asm volatile(
        "ecall"
        : "+r"(a0), "+r"(a1)
        : "r"(a2), "r"(a3), "r"(a4), "r"(a5), "r"(a6), "r"(a7) 
        : "memory"
    );

    return (struct sbiret) {
        .error = (int32_t) a0,
        .uvalue = a1,
    };
}

struct sbiret
sbi_set_timer(uint64_t stime_value)
{
    uint32_t arg0 = (uint32_t) stime_value;
    uint32_t arg1 = (stime_value >> 32);

    return sbi_generic(
        arg0,
        arg1,
        0,
        0,
        0,
        0,
        FID_TIME_SBI_SET_TIMER,
        EID_TIME
    );
}

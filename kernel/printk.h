#pragma once
#include<stdint.h>

#define STRINGIFY_(x) #x
#define STRINGIFY(x) STRINGIFY_(x) // __LINE__ enters as literal int here
#define ASSERT(cond) do \
{ \
    if (!(cond)) { \
        panic(__FILE__ ":" STRINGIFY(__LINE__) ": ASSERT(" #cond ") failed"); \
    } \
} while (0)

void printint(uint32_t, uint32_t, int);
void panic(const char *) __attribute__((noreturn));

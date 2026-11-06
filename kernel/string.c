#include "string.h"

void *
memset(void *dest, char ch, uint32_t count)
{
    char *cdest = (char *) dest;
    for (uint32_t i = 0; i < count; i++) {
        cdest[i] = ch;
    }
    return dest;
}

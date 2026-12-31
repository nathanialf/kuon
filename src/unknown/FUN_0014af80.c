#include "unknown.h"

void MemFree(void *p)
{
    if (p) {
        D_00257f4c -= FreeMemory(p);
    }
}

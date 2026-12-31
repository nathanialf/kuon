#include "unknown.h"

void SetNextVramAddr(int size)
{
    D_00257b18->current += size;
}

#include "unknown.h"

void FUN_001484c0(int channel, int mask, void *handler)
{
    FsSpuMmng_AddMemBlock(channel, mask, handler);
}

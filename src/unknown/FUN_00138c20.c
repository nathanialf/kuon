#include "unknown.h"

void InitFileSystem(void)
{
    sceSifInitRpc(0);
    sceSifInitIopHeap();
    sceSifLoadFileReset();
    sceFsReset();
    while (!sceCdInit(0)) {}
    sceCdMmode(2);
}

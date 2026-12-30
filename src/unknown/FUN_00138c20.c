#include "unknown.h"

void FUN_00138c20(void)
{
    sceSifInitRpc(0);
    sceSifInitIopHeap();
    sceSifLoadFileReset();
    FUN_00111d78();
    while (!sceCdInit(0)) {}
    sceCdMmode(2);
}

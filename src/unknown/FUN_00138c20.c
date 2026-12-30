#include "unknown.h"

void FUN_00138c20(void)
{
    sceSifInitRpc(0);
    sceSifInitIopHeap();
    sceSifLoadFileReset();
    FUN_00111d78();
    while (!FUN_0011b390(0)) {}
    sceCdMmode(2);
}

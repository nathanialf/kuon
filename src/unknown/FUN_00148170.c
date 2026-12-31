#include "unknown.h"

int fssdCleanup(void)
{
    if (D_00257f24 && D_00257f28) {
        TerminateThread(D_00257b1c);
        DeleteThread(D_00257b1c);
        sceSifRemoveRpc(D_00783540, D_00783590);
        sceSifRemoveRpcQueue(D_00783590);
    }
    D_00257f24 = 0;
    D_00257f28 = 0;
    return 1;
}

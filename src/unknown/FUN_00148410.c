#include "unknown.h"

void IopToEeRpcThread(void)
{
    sceSifInitRpc(0);
    sceSifSetRpcQueue(D_00783590, GetThreadId());
    sceSifRegisterRpc(D_00783540, 4138, IopToEeRpcDispatch, D_00783140, 0, 0, D_00783590);
    sceSifRpcLoop(D_00783590);
}

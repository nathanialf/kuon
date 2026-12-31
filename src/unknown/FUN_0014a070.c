#include "unknown.h"

void fssdsynthSystemStart(void)
{
    if (D_00784950.started != 1) {
        fssdCallRpcVoid(4, 1, 1024);
        D_00784950.started = 1;
    }
}

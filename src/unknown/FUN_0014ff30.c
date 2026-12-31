#include "unknown.h"

void SetMyNormalMode(void)
{
    Unknown006a1450 *obj = &D_006a1450[160];
    Unknown006a1450Work *work = obj->work;

    FUN_00132600(0);
    SetMyPadMode(0);
    SetMyStay(obj, work, 0);
    FUN_001939c0(1);
}

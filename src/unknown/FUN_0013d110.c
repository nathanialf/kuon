#include "unknown.h"

void InitMdlMng(void)
{
    Unknown006a1450 *obj;

    for (obj = D_006a1450; obj != &D_006a1450[770]; obj++) {
        obj->kind = 0;
    }
}

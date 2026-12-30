#include "unknown.h"

void FUN_00150d60(void)
{
    Unknown006a1450 *obj = &D_006a1450[160];

    FUN_001543e0(obj, obj->work, 0);
    FUN_0012f170(obj, 0.0f);
    obj->hidden = 0;
    obj->locked = 0;
    obj->position.y += 0.05f;
    FUN_0012faf0(obj);
    obj->pad308 = FUN_0015d7e0(obj);
    FUN_001695e0(obj, D_0022b430, 1);
    FUN_0012fcf0(obj);
    FUN_00169500(obj, 30);
}

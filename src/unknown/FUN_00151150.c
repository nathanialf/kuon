#include "unknown.h"

void SetMyWeaponId(Unknown006a1450 *obj, unsigned char slot)
{
    Unknown006a1450Work *work = obj->work;
    Unknown006a1450 *weapon;
    unsigned char visible;

    if (slot < 3) {
        weapon = &D_006a1450[work->slot + 751];
        visible = weapon->visible;
        weapon->visible = 1;
        work->slot = slot;
        weapon = &D_006a1450[work->slot + 751];
        weapon->visible = visible;
    }
}

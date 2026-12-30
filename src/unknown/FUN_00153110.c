#include "unknown.h"

void FUN_00153110(void)
{
    Unknown006a1450 *obj = &D_006a1450[160];
    Unknown00625c50 *model = D_00625c50;
    Unknown006a1450 *weapon = &D_006a1450[751];
    Unknown00625c50 *weaponModel = &D_00625c50[268];
    Unknown006a1450Work *work;
    int i;

    FUN_001696f0(obj);
    work = obj->work;
    if (work->effect != -1) {
        FUN_001ab7a0(work->effect);
        work->effect = -1;
    }
    FUN_0013c730(obj);
    FUN_0013c810(model, 1);
    for (i = 0; i < 3; i++) {
        FUN_0013c730(weapon);
        FUN_0013c810(weaponModel, 1);
        weapon++;
        weaponModel++;
    }
}

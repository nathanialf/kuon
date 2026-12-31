#include "unknown.h"

void MyFree(void)
{
    Unknown006a1450 *obj = &D_006a1450[160];
    Unknown00625c50 *model = D_00625c50;
    Unknown006a1450 *weapon = &D_006a1450[751];
    Unknown00625c50 *weaponModel = &D_00625c50[268];
    Unknown006a1450Work *work;
    int i;

    CsMngFreeRtaData(obj);
    work = obj->work;
    if (work->effect != -1) {
        SND_Stop(work->effect);
        work->effect = -1;
    }
    FreeMdlMng(obj);
    FreeMdlData(model, 1);
    for (i = 0; i < 3; i++) {
        FreeMdlMng(weapon);
        FreeMdlData(weaponModel, 1);
        weapon++;
        weaponModel++;
    }
}

#include "unknown.h"

void StabilizeMyCloth(void)
{
    Unknown006a1450 *obj = &D_006a1450[160];

    SetMyStay(obj, obj->work, 0);
    SetHokanFrame(obj, 0.0f);
    obj->hidden = 0;
    obj->locked = 0;
    obj->position.y += 0.05f;
    MasterMove(obj);
    obj->pad308 = CheckHitMap(obj);
    CsMngRtaSetMat(obj, D_0022b430, 1);
    PlayMi3(obj);
    CsMngStabilize(obj, 30);
}

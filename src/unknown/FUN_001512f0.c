#include "unknown.h"

void FUN_001512f0(void)
{
    Unknown006a1450 *obj = &D_006a1450[160];
    Unknown006a1450Work *work = obj->work;
    Vector4 position = {0.0f, 0.09f, 0.0f, 1.0f};

    FUN_00103758(&position, obj->world[17], &position);
    position.x = obj->position.x - 0.2f * sinf(obj->rotation.y);
    position.z = obj->position.z - 0.2f * FUN_00121768(obj->rotation.y);
    position.y = obj->position.y - 1.0f;
    FUN_001bc6b0(work->voice, &position);
}

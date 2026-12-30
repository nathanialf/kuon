#include "unknown.h"

void FUN_0013c380(Unknown006a1450 *obj, Vector4 *position)
{
    float x;
    float z;

    obj->target = NULL;
    x = position->x - obj->position.x;
    z = position->z - obj->position.z;
    obj->targetAngle = FUN_0013bb60(-x, -z);
    obj->targetDistance = sqrtf(x * x + z * z);
}

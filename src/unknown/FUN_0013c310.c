#include "unknown.h"

void FUN_0013c310(Unknown006a1450 *obj, Unknown006a1450 *target)
{
    float x;
    float z;

    obj->target = target;
    x = target->position.x - obj->position.x;
    z = target->position.z - obj->position.z;
    obj->targetAngle = FUN_0013bb60(-x, -z);
    obj->targetDistance = sqrtf(x * x + z * z);
}

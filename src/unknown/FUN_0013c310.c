#include "unknown.h"

void SetModelTargetToModel(Unknown006a1450 *obj, Unknown006a1450 *target)
{
    float x;
    float z;

    obj->target = target;
    x = target->position.x - obj->position.x;
    z = target->position.z - obj->position.z;
    obj->targetAngle = Math_VectorToAngle(-x, -z);
    obj->targetDistance = sqrtf(x * x + z * z);
}

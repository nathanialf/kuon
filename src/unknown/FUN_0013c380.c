#include "unknown.h"

void SetModelTargetToPos(Unknown006a1450 *obj, Vector4 *position)
{
    float x;
    float z;

    obj->target = NULL;
    x = position->x - obj->position.x;
    z = position->z - obj->position.z;
    obj->targetAngle = Math_VectorToAngle(-x, -z);
    obj->targetDistance = sqrtf(x * x + z * z);
}

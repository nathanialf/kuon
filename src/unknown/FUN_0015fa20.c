#include "unknown.h"

void EneSetTarget(Unknown006a1450 *obj, Unknown006b2e10Work *work, Unknown006a1450 *target)
{
    float x;
    float z;
    float angle;
    float distance;

    obj->target = NULL;
    x = target->position.x - obj->position.x;
    z = target->position.z - obj->position.z;
    angle = Math_VectorToAngle(-x, -z);
    distance = sqrtf(x * x + z * z) - target->radius;
    obj->target = target;
    obj->targetAngle = angle;
    obj->targetDistance = distance;
}

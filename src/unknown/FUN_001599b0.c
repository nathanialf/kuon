#include "unknown.h"

int CheckHitTargetMdl(Unknown006a1450 *obj, Unknown006a1450 *other, int check)
{
    float x;
    float y;
    float z;
    float radius;
    float distance;

    if (check) {
        if (obj->pad304) {
            return 0;
        }
        if (other->pad304) {
            return 0;
        }
    }
    x = other->position.x - obj->position.x;
    y = other->position.y - obj->position.y;
    z = other->position.z - obj->position.z;
    radius = other->radius + obj->radius;
    distance = x * x + z * z;
    if (y < -other->height || y > obj->height) {
        return 0;
    }
    return !(distance > radius * radius);
}

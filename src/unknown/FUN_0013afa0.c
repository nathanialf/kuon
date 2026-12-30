#include "unknown.h"

float FUN_0013afa0(Vector4 *from, Vector4 *to)
{
    float angle = FUN_00121bb0(to->x - from->x, to->z - from->z);

    if (angle > 3.1415927f) {
        angle -= 6.2831855f * (int)((angle + 3.1415927f) / 6.2831855f);
    }
    if (angle <= -3.1415927f) {
        angle += 6.2831855f * (int)((3.1415927f - angle) / 6.2831855f);
    }
    return angle;
}

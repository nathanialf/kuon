#include "unknown.h"

float Math_GetAngle360(float angle)
{
    if (angle >= 0.0f) {
        return angle;
    }
    return angle + 6.2831855f;
}

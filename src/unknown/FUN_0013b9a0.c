#include "unknown.h"

float Math_GotoAngle(float from, float to, float step)
{
    float difference = to - from;

    if (difference > 3.1415927f) {
        difference -= 6.2831855f;
    } else if (difference < -3.1415927f) {
        difference += 6.2831855f;
    }
    if (difference > step) {
        from += step;
        if (from > 3.1415927f) {
            from -= 6.2831855f;
        }
    } else if (difference < -step) {
        from -= step;
        if (from < -3.1415927f) {
            from += 6.2831855f;
        }
    } else {
        from = to;
    }
    return from;
}

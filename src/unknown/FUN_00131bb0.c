#include "unknown.h"

float HokanLinear(float a, float b)
{
    if (b <= a) {
        return 1.0f;
    }
    return a / b;
}

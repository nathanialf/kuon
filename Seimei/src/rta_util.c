#include "rta_util.h"
#include "Model.h"

#define PI 3.14159265f /* derived name */

/* The arc cosine of 1.000, 0.999, ... -1.000. */
static float s_acosf_table[2001] = {
#include "rta_util/s_acosf_table.inc"
};







































































































































float Rta_Acosf(float _arg)
{
    float ratio;
    float arg = -_arg;
    arg += 1.0f;
    arg *= 1000.0f;
    if (arg > 2000.0f) return PI;
    ratio = arg - (unsigned int)arg;




    return (1.0f - ratio) * s_acosf_table[(unsigned int)arg] + ratio * s_acosf_table[(unsigned int)arg + 1];
}


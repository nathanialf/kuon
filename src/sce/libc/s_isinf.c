/* libc.a member s_isinf.o */
/* newlib's libm/math source, built into libc.a. */
#include <math_private.h>
#include <math.h>

int isinf(double x)
{
    int hx, lx;

    EXTRACT_WORDS(hx, lx, x);
    hx &= 0x7fffffff;
    hx |= ((unsigned int)(lx | (-lx))) >> 31;
    hx = 0x7ff00000 - hx;
    return 1 - (int)(((unsigned int)(hx | (-hx))) >> 31);
}

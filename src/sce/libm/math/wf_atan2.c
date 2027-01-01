/* libm.a member wf_atan2.o: the archive is built for IEEE error handling only
 * (newlib's _IEEE_LIBM), so the wrapper tests nothing. */
#include <math.h>
#include <math_private.h>

float atan2f(float y, float x)
{
    return __ieee754_atan2f(y, x);
}

/* libm.a member wf_pow.o: the archive is built for IEEE error handling only
 * (newlib's _IEEE_LIBM), so the wrapper tests nothing. */
#include <math.h>
#include <math_private.h>

float powf(float x, float y)
{
    return __ieee754_powf(x, y);
}

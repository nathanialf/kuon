/* libm.a member wf_asin.o: the archive is built for IEEE error handling only
 * (newlib's _IEEE_LIBM), so the wrapper tests nothing. */
#include <math.h>
#include <math_private.h>

float asinf(float x)
{
    return __ieee754_asinf(x);
}

/* libm.a member wf_acos.o: the archive is built for IEEE error handling only
 * (newlib's _IEEE_LIBM), so the wrapper tests nothing. */
#include <math.h>
#include <math_private.h>

float acosf(float x)
{
    return __ieee754_acosf(x);
}

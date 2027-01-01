/* libm.a member w_pow.o: the archive is built for IEEE error handling only
 * (newlib's _IEEE_LIBM), so the wrapper tests nothing. */
#include <math.h>
#include <math_private.h>

double pow(double x, double y)
{
    return __ieee754_pow(x, y);
}

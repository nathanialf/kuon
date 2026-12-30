/* libm.a member sf_tan.o */
#include <math_private.h>
#include <math.h>

/* Float<->word access, the public-domain fdlibm idiom (netlib's fdlibm,
   math_private.h), defined in this member. */

#define GET_FLOAT_WORD(i, d)                                                                       \
    do {                                                                                           \
        ieee_float_shape_type gf_u;                                                                \
        gf_u.value = (d);                                                                          \
        (i) = gf_u.word;                                                                           \
    } while (0)
#define SET_FLOAT_WORD(d, i)                                                                       \
    do {                                                                                           \
        ieee_float_shape_type sf_u;                                                                \
        sf_u.word = (i);                                                                           \
        (d) = sf_u.value;                                                                          \
    } while (0)

float tanf(float x)
{
    float y[2], z = 0.0f;
    int n, ix;

    GET_FLOAT_WORD(ix, x);

    /* |x| ~< pi/4 */
    ix &= 0x7fffffff;
    if (ix <= 0x3f490fda) {
        return __kernel_tanf(x, z, 1);
    } else if (!FLT_UWORD_IS_FINITE(ix)) {
        return x - x;
    } else {
        n = __ieee754_rem_pio2f(x, y);
        /* 1 where n is even, -1 where it is odd */
        return __kernel_tanf(y[0], y[1], 1 - ((n & 1) << 1));
    }
}

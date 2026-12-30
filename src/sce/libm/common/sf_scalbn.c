/* libm.a member sf_scalbn.o */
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

/* fdlibm's constant table: the member's whole .rodata (0x10, four words in
 * declaration order).  The code loads each one as an immediate, so the table
 * is referenced by nothing. */
static const float two25 = 3.355443200e+07, /* 0x4c000000 */
    twom25 = 2.9802322388e-08,              /* 0x33000000 */
    huge = 1.0e+30, tiny = 1.0e-30;

float scalbnf(float x, int n)
{
    int k, ix;
    unsigned int hx;

    GET_FLOAT_WORD(ix, x);
    hx = ix & 0x7fffffff;
    k = hx >> 23; /* extract exponent */
    if (FLT_UWORD_IS_ZERO(hx))
        return x; /* +-0 */
    if (!FLT_UWORD_IS_FINITE(hx))
        return x + x; /* NaN or Inf */
    if (FLT_UWORD_IS_SUBNORMAL(hx)) {
        x *= two25;
        GET_FLOAT_WORD(ix, x);
        k = ((ix & 0x7f800000) >> 23) - 25;
        if (n < -50000)
            return tiny * x; /*underflow*/
    }
    k = k + n;
    if (k > FLT_LARGEST_EXP)
        return huge * copysignf(huge, x); /* overflow  */
    if (k > 0) {                          /* normal result */
        SET_FLOAT_WORD(x, (ix & 0x807fffff) | (k << 23));
        return x;
    }
    if (k < FLT_SMALLEST_EXP) {
        if (n > 50000)                        /* in case integer overflow in n+k */
            return huge * copysignf(huge, x); /*overflow*/
        else
            return tiny * copysignf(tiny, x); /*underflow*/
    }
    k += 25; /* subnormal result */
    SET_FLOAT_WORD(x, (ix & 0x807fffff) | (k << 23));
    return x * twom25;
}

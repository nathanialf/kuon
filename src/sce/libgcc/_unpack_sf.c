/* libgcc.a member _unpack_sf.o */
#include "fp-bit.h"

void __unpack_f(FLO_union_type *src, fp_number_type *dst)
{
    unsigned int fraction = src->bits.fraction;
    int exp = src->bits.exp;
    int sign = src->bits.sign;

    dst->sign = sign;
    if (exp == 0) {
        /* no denormals: the fraction does not matter */
        dst->class = CLASS_ZERO;
    } else {
        /* no infinity and no NaN: every other exponent is a number */
        dst->normal_exp = exp - EXPBIAS_F;
        dst->class = CLASS_NUMBER;
        dst->fraction = (fraction << NGARDS_F) | IMPLICIT_1_F;
    }
}

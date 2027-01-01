/* libgcc.a member _pack_sf.o */
#include "fp-bit.h"

float __pack_f(fp_number_type *src)
{
    FLO_union_type dst;
    unsigned int fraction = src->fraction;
    int sign = src->sign;
    int exp = 0;

    if (iszero_f(src)) {
        fraction = 0;
    } else if (fraction == 0) {
        exp = 0;
    } else if (src->normal_exp < 1 - EXPBIAS_F) {
        /* no denormals: what is too small is zero */
        fraction = 0;
    } else if (src->normal_exp > EXPBIAS_F + 1 ||
               (src->normal_exp == EXPBIAS_F + 1 && fraction >= IMPLICIT_2_F)) {
        exp = EXPMAX_F;
        fraction = 0;
    } else {
        /* the largest exponent is an ordinary one */
        exp = src->normal_exp + EXPBIAS_F;
        fraction >>= NGARDS_F;
    }
    dst.bits.fraction = fraction;
    dst.bits.exp = exp;
    dst.bits.sign = sign;
    return dst.value;
}

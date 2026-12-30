/* libgcc.a member _unpack_df.o */
#include "fp-bit.h"

void __unpack_d(FLO_union_type_d *src, fp_number_type_d *dst)
{
    unsigned long long fraction = src->bits.fraction;
    int exp = src->bits.exp;
    int sign = src->bits.sign;

    dst->sign = sign;
    if (exp == 0) {
        /* no denormals: the fraction does not matter */
        dst->class = CLASS_ZERO;
    } else if (exp == EXPMAX_D) {
        /* infinity unpacks as a number too: the largest exponent and one */
        dst->normal_exp = EXPBIAS_D;
        if (fraction == 0) {
            dst->class = CLASS_INFINITY;
            dst->fraction.ll = IMPLICIT_1_D;
        } else {
            if (fraction & QUIET_NAN_D) {
                dst->class = CLASS_QNAN;
            } else {
                dst->class = CLASS_SNAN;
            }
            dst->fraction.ll = fraction;
        }
    } else {
        dst->normal_exp = exp - EXPBIAS_D;
        dst->class = CLASS_NUMBER;
        dst->fraction.ll = (fraction << NGARDS_D) | IMPLICIT_1_D;
    }
}

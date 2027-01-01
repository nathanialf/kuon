/* libgcc.a member _pack_df.o */
#include "fp-bit.h"

long long __pack_d(fp_number_type_d *src)
{
    FLO_union_type_d dst;
    unsigned long long fraction = src->fraction.ll;
    int sign = src->sign;
    int exp = 0;

    if (isnan_d(src)) {
        exp = EXPMAX_D;
        fraction |= QUIET_NAN_D;
    } else if (isinf_d(src)) {
        exp = EXPMAX_D;
        fraction = 0;
    } else if (iszero_d(src)) {
        exp = 0;
        fraction = 0;
    } else if (fraction == 0) {
        exp = 0;
    } else {
        if (src->normal_exp < 1 - EXPBIAS_D) {
            /* no denormals: what is too small is zero */
            exp = 0;
            fraction = 0;
        } else if (src->normal_exp > EXPBIAS_D) {
            exp = EXPMAX_D;
            fraction = 0;
        } else {
            exp = src->normal_exp + EXPBIAS_D;
            fraction >>= NGARDS_D;
        }
    }
    dst.bits.fraction = fraction;
    dst.bits.exp = exp;
    dst.bits.sign = sign;
    return dst.value;
}

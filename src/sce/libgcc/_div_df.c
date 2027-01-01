/* libgcc.a member _div_df.o */
#include "fp-bit.h"

static __inline__ fp_number_type_d *_fpdiv_parts(fp_number_type_d *a, fp_number_type_d *b)
{
    unsigned long long bit;
    unsigned long long numerator;
    unsigned long long denominator;
    unsigned long long quotient;

    if (isnan_d(a))
        return a;
    if (isnan_d(b))
        return b;
    a->sign = a->sign ^ b->sign;

    if (isinf_d(a) || iszero_d(a)) {
        if (a->class == b->class)
            return nan_d();
        return a;
    }
    if (isinf_d(b)) {
        a->fraction.ll = 0;
        a->normal_exp = 0;
        return a;
    }
    if (iszero_d(b)) {
        a->class = CLASS_INFINITY;
        return a;
    }

    /* numerator / denominator with the quotient's implicit one at bit 60,
       one bit at a time */
    a->normal_exp = a->normal_exp - b->normal_exp;
    numerator = a->fraction.ll;
    denominator = b->fraction.ll;
    if (numerator < denominator) {
        numerator *= 2;
        a->normal_exp--;
    }
    bit = IMPLICIT_1_D;
    quotient = 0;
    while (bit) {
        if (numerator >= denominator) {
            quotient |= bit;
            numerator -= denominator;
        }
        bit >>= 1;
        numerator *= 2;
    }
    a->fraction.ll = quotient;
    return a;
}

long long dpdiv(long arg_a, long arg_b)
{
    FLO_union_type_d au, bu;
    fp_number_type_d a, b;

    au.value = arg_a;
    bu.value = arg_b;
    __unpack_d(&au, &a);
    __unpack_d(&bu, &b);
    return __pack_d(_fpdiv_parts(&a, &b));
}

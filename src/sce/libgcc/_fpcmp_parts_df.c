/* libgcc.a member _fpcmp_parts_df.o */
#include "fp-bit.h"

/* -1, 0 or 1 for a < b, a == b or a > b; a NaN compares greater */
int __fpcmp_parts_d(fp_number_type_d *a, fp_number_type_d *b)
{
    if (isnan_d(a) || isnan_d(b))
        return 1;
    if (isinf_d(a) && isinf_d(b))
        return b->sign - a->sign;
    if (isinf_d(a))
        return a->sign ? -1 : 1;
    if (isinf_d(b))
        return b->sign ? 1 : -1;
    if (iszero_d(a) && iszero_d(b))
        return 0;
    if (iszero_d(a))
        return b->sign ? 1 : -1;
    if (iszero_d(b))
        return a->sign ? -1 : 1;

    /* two numbers: the signs, then the exponents, then the fractions */
    if (a->sign != b->sign)
        return a->sign ? -1 : 1;
    if (a->normal_exp > b->normal_exp)
        return a->sign ? -1 : 1;
    if (a->normal_exp < b->normal_exp)
        return a->sign ? 1 : -1;
    if (a->fraction.ll > b->fraction.ll)
        return a->sign ? -1 : 1;
    if (a->fraction.ll < b->fraction.ll)
        return a->sign ? 1 : -1;
    return 0;
}

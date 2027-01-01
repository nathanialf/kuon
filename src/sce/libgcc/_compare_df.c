/* libgcc.a member _compare_df.o */
#include "fp-bit.h"

int dpcmp(long arg_a, long arg_b)
{
    FLO_union_type_d au, bu;
    fp_number_type_d a, b;

    au.value = arg_a;
    bu.value = arg_b;
    __unpack_d(&au, &a);
    __unpack_d(&bu, &b);
    return __fpcmp_parts_d(&a, &b);
}

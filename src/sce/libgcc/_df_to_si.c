/* libgcc.a member _df_to_si.o */
#include "fp-bit.h"

int dptoli(long arg_a)
{
    FLO_union_type_d au;
    fp_number_type_d a;
    int tmp;

    au.value = arg_a;
    __unpack_d(&au, &a);

    if (iszero_d(&a)) {
        return 0;
    }
    if (isnan_d(&a)) {
        return 0;
    }
    if (isinf_d(&a)) {
        return a.sign ? (-0x7FFFFFFF) - 1 : 0x7FFFFFFF;
    }
    if (a.normal_exp < 0) {
        return 0;
    }
    if (a.normal_exp > 30) {
        return a.sign ? (-0x7FFFFFFF) - 1 : 0x7FFFFFFF;
    }
    tmp = a.fraction.ll >> (60 - a.normal_exp);
    return a.sign ? -tmp : tmp;
}

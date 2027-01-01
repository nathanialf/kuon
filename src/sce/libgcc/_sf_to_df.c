/* libgcc.a member _sf_to_df.o */
#include "fp-bit.h"

long long fptodp(float arg_a)
{
    fp_number_type in;
    FLO_union_type au;

    au.value = arg_a;
    __unpack_f(&au, &in);
    return __make_dp(in.class, in.sign, in.normal_exp, (unsigned long long)in.fraction << 30);
}

/* libgcc.a member _make_df.o */
#include "fp-bit.h"

long long __make_dp(int class, int sign, int exp, unsigned long long frac)
{
    fp_number_type_d in;

    in.class = class;
    in.sign = sign;
    in.normal_exp = exp;
    in.fraction.ll = frac;
    return __pack_d(&in);
}

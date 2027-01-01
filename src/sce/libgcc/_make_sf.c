/* libgcc.a member _make_sf.o */
#include "fp-bit.h"

float __make_fp(int class, int sign, int exp, unsigned int frac)
{
    fp_number_type in;

    in.class = class;
    in.sign = sign;
    in.normal_exp = exp;
    in.fraction = frac;
    return __pack_f(&in);
}

/* libgcc.a member _df_to_sf.o */
#include "fp-bit.h"

float dptofp(long arg_a)
{
    FLO_union_type_d au;
    fp_number_type_d in;
    int sffrac;

    au.value = arg_a;
    __unpack_d(&au, &in);
    sffrac = in.fraction.ll >> 30;
    /* the bits shifted out leave a sticky one in the guards */
    if ((in.fraction.ll & 0x3FFFFFFF) != 0)
        sffrac |= 1;
    return __make_fp(in.class, in.sign, in.normal_exp, sffrac);
}

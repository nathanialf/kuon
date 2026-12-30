/* libgcc.a member _muldi3.o */
#include "libgcc2.h"

typedef int SItype;

typedef unsigned int USItype;

typedef long long DItype;

struct DIstruct {
    SItype low, high;
};

typedef union {
    struct DIstruct s;
    DItype ll;
} DIunion;

DItype __muldi3(DItype u, DItype v)
{
    DIunion w;
    DIunion uu, vv;
    DIunion low;

    uu.ll = u;
    vv.ll = v;

    /* longlong.h's __umulsidi3: the 64-bit product of two words */
    __asm__("multu %2,%3" : "=l"(low.s.low), "=h"(low.s.high) : "d"(uu.s.low), "d"(vv.s.low));
    w.ll = low.ll;
    w.s.high += ((USItype)uu.s.low * (USItype)vv.s.high + (USItype)uu.s.high * (USItype)vv.s.low);

    return w.ll;
}

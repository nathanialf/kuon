/*
 * sce/mprec.h
 *
 * newlib's own header of the big-integer arithmetic that dtoa and strtod
 * share with mprec, and of a double's halves.  This build: FLT_ROUNDS 0 (the
 * EE truncates, so strtod has no fast path), no Sudden_Underflow, no
 * ROUND_BIASED, doubles 64-bit IEEE little-endian.
 */
#ifndef SCE_LIBC_MPREC_H
#define SCE_LIBC_MPREC_H

#include <reent.h>

typedef unsigned int ULong;
typedef struct _Bigint _Bigint;

#define Long int
#define _CONST const
#define DBL_DIG 15
#define DBL_MAX_EXP 1024
#define DBL_MAX_10_EXP 308
#define FLT_RADIX 2
#define FLT_ROUNDS 0

union double_union {
    double d;
    ULong i[2];
};

/* IEEE_8087 (little endian): word0 is the high half. */
#define word0(x) ((x).i[1])
#define word1(x) ((x).i[0])
#define Exp_shift 20
#define Exp_shift1 20
#define Exp_msk1 ((ULong)0x100000L)
#define Exp_mask ((ULong)0x7ff00000L)
#define P 53
#define Bias 1023
#define Emin (-1022)
#define Exp_1 ((ULong)0x3ff00000L)
#define Exp_11 ((ULong)0x3ff00000L)
#define Ebits 11
#define Frac_mask ((ULong)0xfffffL)
#define Frac_mask1 ((ULong)0xfffffL)
#define Ten_pmax 22
#define Bletch 0x10
#define Bndry_mask ((ULong)0xfffffL)
#define Bndry_mask1 ((ULong)0xfffffL)
#define LSB 1
#define Sign_bit ((ULong)0x80000000L)
#define Log2P 1
#define Tiny0 0
#define Tiny1 1
#define Quick_max 14
#define Int_max 14
#define rounded_product(a, b) a *= b
#define rounded_quotient(a, b) a /= b
#define Big0 (Frac_mask1 | Exp_msk1 * (DBL_MAX_EXP + Bias - 1))
#define Big1 ((ULong)0xffffffffL)
#define n_bigtens 5
#define Bcopy(x, y)                                                                                \
    memcpy((char *)&x->_sign, (char *)&y->_sign, y->_wds * sizeof(Long) + 2 * sizeof(int))
#define tens __mprec_tens
#define bigtens __mprec_bigtens
#define tinytens __mprec_tinytens
#define Balloc _Balloc
#define Bfree _Bfree
#define s2b _s2b
#define i2b _i2b
#define mult _multiply
#define pow5mult _pow5mult
#define lshift _lshift
#define cmp __mcmp
#define diff __mdiff
#define ulp _ulp
#define d2b _d2b
#define ratio _ratio

_Bigint *_Balloc(Reent *ptr, int k);
void _Bfree(Reent *ptr, _Bigint *v);
_Bigint *_multadd(Reent *ptr, _Bigint *b, int m, int a);
_Bigint *_s2b(Reent *ptr, const char *s, int nd0, int nd, unsigned int y9);
int _hi0bits(unsigned int x);
int _lo0bits(unsigned int *y);
_Bigint *_i2b(Reent *ptr, int i);
_Bigint *_multiply(Reent *ptr, _Bigint *a, _Bigint *b);
_Bigint *_pow5mult(Reent *ptr, _Bigint *b, int k);
_Bigint *_lshift(Reent *ptr, _Bigint *b, int k);
int __mcmp(_Bigint *a, _Bigint *b);
_Bigint *__mdiff(Reent *ptr, _Bigint *a, _Bigint *b);
double _ulp(double x);
double _b2d(_Bigint *a, int *e);
_Bigint *_d2b(Reent *ptr, double d, int *e, int *bits);
double _ratio(_Bigint *a, _Bigint *b);

char *_dtoa_r(Reent *ptr, double _d, int mode, int ndigits, int *decpt, int *sign, char **rve);

#endif /* SCE_LIBC_MPREC_H */

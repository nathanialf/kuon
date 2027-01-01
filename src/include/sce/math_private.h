/*
 * sce/math_private.h
 *
 * The record shapes this archive's members share, under the public name the
 * archive's own sources use for this header.  The shapes follow the members'
 * loads and stores; nothing here is copied from an SDK header.
 */
#ifndef SCE_LIBM_MATH_PRIVATE_H
#define SCE_LIBM_MATH_PRIVATE_H

typedef union {
    float value;
    unsigned int word;
} ieee_float_shape_type;

/* A double's two words; the EE is little-endian. */
typedef union {
    double value;

    struct {
        unsigned int lsw;
        unsigned int msw;
    } parts;
} ieee_double_shape_type;

/* A float or a double as its words and back, fdlibm's macros of this header. */
#define EXTRACT_WORDS(ix0, ix1, d)                                                                 \
    do {                                                                                           \
        ieee_double_shape_type ew_u;                                                               \
        ew_u.value = (d);                                                                          \
        (ix0) = ew_u.parts.msw;                                                                    \
        (ix1) = ew_u.parts.lsw;                                                                    \
    } while (0)
#define INSERT_WORDS(d, ix0, ix1)                                                                  \
    do {                                                                                           \
        ieee_double_shape_type iw_u;                                                               \
        iw_u.parts.msw = (ix0);                                                                    \
        iw_u.parts.lsw = (ix1);                                                                    \
        (d) = iw_u.value;                                                                          \
    } while (0)
#define GET_HIGH_WORD(i, d)                                                                        \
    do {                                                                                           \
        ieee_double_shape_type gh_u;                                                               \
        gh_u.value = (d);                                                                          \
        (i) = gh_u.parts.msw;                                                                      \
    } while (0)
#define SET_HIGH_WORD(d, v)                                                                        \
    do {                                                                                           \
        ieee_double_shape_type sh_u;                                                               \
        sh_u.value = (d);                                                                          \
        sh_u.parts.msw = (v);                                                                      \
        (d) = sh_u.value;                                                                          \
    } while (0)
#define SET_LOW_WORD(d, v)                                                                         \
    do {                                                                                           \
        ieee_double_shape_type sl_u;                                                               \
        sl_u.value = (d);                                                                          \
        sl_u.parts.lsw = (v);                                                                      \
        (d) = sl_u.value;                                                                          \
    } while (0)
#define GET_FLOAT_WORD(i, d)                                                                       \
    do {                                                                                           \
        ieee_float_shape_type gf_u;                                                                \
        gf_u.value = (d);                                                                          \
        (i) = gf_u.word;                                                                           \
    } while (0)
#define SET_FLOAT_WORD(d, i)                                                                       \
    do {                                                                                           \
        ieee_float_shape_type sf_u;                                                                \
        sf_u.word = (i);                                                                           \
        (d) = sf_u.value;                                                                          \
    } while (0)

/*
 * What a float word's magnitude (the sign bit cleared) stands for on the
 * EE's FPU: it has no infinity, no NaN and no denormal, so exponent 255 is
 * ordinary and everything below the smallest normal reads as zero.  The
 * macro names are newlib's.
 */
#define FLT_UWORD_IS_FINITE(x) 1
#define FLT_UWORD_IS_NAN(x) 0
#define FLT_UWORD_IS_INFINITE(x) 0
#define FLT_UWORD_IS_ZERO(x) ((x) < 0x00800000)
#define FLT_UWORD_IS_SUBNORMAL(x) 0
#define FLT_UWORD_MAX 0x7fffffff
#define FLT_LARGEST_EXP (FLT_UWORD_MAX >> 23)
#define FLT_SMALLEST_EXP 1
#define FLT_UWORD_EXP_MAX 0x43010000 /* 129.0f: 2**129 is out of range */
#define FLT_UWORD_EXP_MIN 0x42fc0000 /* 126.0f: 2**-126 is the smallest normal */

float __ieee754_acosf(float x);
float __ieee754_asinf(float x);
float __ieee754_atan2f(float y, float x);
float __ieee754_fmodf(float x, float y);
int __ieee754_rem_pio2f(float x, float *y);
float __ieee754_sqrtf(float x);
float __kernel_cosf(float x, float y);

int __kernel_rem_pio2f(float *x, float *y, int e0, int nx, int prec, const int *ipio2);

float __kernel_sinf(float x, float y, int iy);
float __kernel_tanf(float x, float y, int iy);
float __ieee754_powf(float x, float y);
double __ieee754_pow(double x, double y);
double __ieee754_sqrt(double x);

#endif /* SCE_LIBM_MATH_PRIVATE_H */

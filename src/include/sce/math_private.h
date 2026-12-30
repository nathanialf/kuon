/*
 * sce/libm/math_private.h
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

float __ieee754_acosf(float x);             /* definition in sce/ */
float __ieee754_asinf(float x);             /* definition in sce/ */
float __ieee754_atan2f(float y, float x);   /* definition in sce/ */
float __ieee754_fmodf(float x, float y);    /* definition in sce/ */
int __ieee754_rem_pio2f(float x, float *y); /* definition in sce/ */
float __ieee754_sqrtf(float x);             /* definition in sce/ */
float __kernel_cosf(float x, float y);      /* definition in sce/ */

int __kernel_rem_pio2f(float *x, float *y, int e0, int nx, int prec,
                       const int *ipio2); /* definition in sce/ */

float __kernel_sinf(float x, float y, int iy); /* definition in sce/ */

#endif /* SCE_LIBM_MATH_PRIVATE_H */

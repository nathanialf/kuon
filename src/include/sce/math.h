/*
 * sce/math.h
 *
 * The library's declarations, under the public name of the header for them
 * (math.h).  Nothing here is copied from an SDK header.
 */
#ifndef SCE_LIBM_MATH_H
#define SCE_LIBM_MATH_H

/* newlib's library-version switch (its math.h names): s_lib_ver.c defines
   the one word, the float wrappers test it. */
enum __fdlibm_version { __fdlibm_ieee = -1, __fdlibm_svid, __fdlibm_xopen, __fdlibm_posix };

#define _LIB_VERSION_TYPE enum __fdlibm_version
#define _LIB_VERSION __fdlib_version

extern const _LIB_VERSION_TYPE _LIB_VERSION;

#define _IEEE_ __fdlibm_ieee
#define _SVID_ __fdlibm_svid
#define _XOPEN_ __fdlibm_xopen
#define _POSIX_ __fdlibm_posix

float acosf(float x);
float asinf(float x);
float atan2f(float y, float x);
float atanf(float x);
float fabsf(float x);
float floorf(float x);
float fmodf(float x, float y);
float sqrtf(float x); /* compiled to sqrt.s */
float sinf(float x);
float copysignf(float x, float y);
int isnanf(float x);

/* newlib's math.h: the record the wrappers hand matherr */
struct exception {
    int type;      /* 0x0 */
    char *name;    /* 0x4 */
    double arg1;   /* 0x8 */
    double arg2;   /* 0x10 */
    double retval; /* 0x18 */
    int err;       /* 0x20 */
};

int matherr(struct exception *x);
float scalbnf(float x, int n);
int isinf(long long x);
int isnan(long long x);
float cosf(float x);
float tanf(float x);
float powf(float x, float y);
double pow(double x, double y);
double fabs(double x);
double copysign(double x, double y);
double scalbn(double x, int n);

#endif /* SCE_LIBM_MATH_H */

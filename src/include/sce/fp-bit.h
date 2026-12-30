/*
 * sce/libgcc/fp-bit.h
 *
 * The unpacked numbers libgcc's software floating point members share, under
 * the public name libgcc uses for this header.  libgcc compiles its fp-bit.c
 * once per entry point, one archive member each, so this tree has one source
 * per member.  The record shapes follow the members' loads and stores;
 * nothing here is copied from an SDK header.
 *
 * The EE's single-precision format has no infinity, no NaN and no denormal,
 * and its FPU truncates; the software double follows it in the last two: a
 * denormal reads and writes as zero and nothing rounds.
 */
#ifndef SCE_LIBGCC_FP_BIT_H
#define SCE_LIBGCC_FP_BIT_H

#define CLASS_SNAN 0
#define CLASS_QNAN 1
#define CLASS_ZERO 2
#define CLASS_NUMBER 3
#define CLASS_INFINITY 4

/* The single number in unpacked form: 32 fraction bits, 7 of them guards, so
   the implicit one sits at bit 30. */
typedef struct {
    unsigned int class;
    int sign;
    int normal_exp;
    unsigned int fraction;
} fp_number_type;

#define EXPBIAS_F 127
#define EXPMAX_F 0xFF
#define NGARDS_F 7
#define IMPLICIT_1_F 0x40000000
#define IMPLICIT_2_F 0x80000000

typedef union {
    struct {
        unsigned int fraction : 23;
        unsigned int exp : 8;
        unsigned int sign : 1;
    } bits;

    float value;
} FLO_union_type;

/* The double number in unpacked form: 64 fraction bits, 8 of them guards, so
   the implicit one sits at bit 60. */
typedef struct {
    unsigned int class;
    int sign;
    int normal_exp;

    union {
        unsigned long long ll;
        unsigned int l[2];
    } fraction;
} fp_number_type_d;

#define EXPBIAS_D 1023
#define EXPMAX_D 0x7FF
#define NGARDS_D 8
#define QUIET_NAN_D 0x8000000000000ULL
#define IMPLICIT_1_D 0x1000000000000000ULL
#define IMPLICIT_2_D 0x2000000000000000ULL

typedef union {
    struct {
        unsigned long long fraction : 52;
        unsigned int exp : 11;
        unsigned int sign : 1;
    } bits;

    long long value;
} FLO_union_type_d;

static __inline__ int iszero_f(fp_number_type *x)
{
    return x->class == CLASS_ZERO;
}

static __inline__ int isnan_d(fp_number_type_d *x)
{
    return x->class == CLASS_SNAN || x->class == CLASS_QNAN;
}

static __inline__ int isinf_d(fp_number_type_d *x)
{
    return x->class == CLASS_INFINITY;
}

static __inline__ int iszero_d(fp_number_type_d *x)
{
    return x->class == CLASS_ZERO;
}

/* the NaN the arithmetic hands back for inf - inf, 0 * inf and 0 / 0 */
extern const fp_number_type_d __thenan_df; /* definition in sce/libgcc/_thenan_df.c */

static __inline__ fp_number_type_d *nan_d(void)
{
    return (fp_number_type_d *)&__thenan_df;
}

float __pack_f(fp_number_type *src);                                        /* definition in sce/ */
void __unpack_f(FLO_union_type *src, fp_number_type *dst);                  /* definition in sce/ */
float __make_fp(int class, int sign, int exp, unsigned int frac);           /* definition in sce/ */
long long __pack_d(fp_number_type_d *src);                                  /* definition in sce/ */
void __unpack_d(FLO_union_type_d *src, fp_number_type_d *dst);              /* definition in sce/ */
long long __make_dp(int class, int sign, int exp, unsigned long long frac); /* definition in sce/ */
int __fpcmp_parts_d(fp_number_type_d *a, fp_number_type_d *b);              /* definition in sce/ */

#endif /* SCE_LIBGCC_FP_BIT_H */

/*
 * sce/libc_internal.h  (derived name: the file name is ours)
 *
 * newlib's declarations that are not in its public headers (its own
 * stdio/local.h, stdlib/mprec.h and malloc internals): the stream
 * primitives the stdio members share, the big-integer helpers dtoa and
 * strtod share with mprec, and the malloc arena state.  The record types are
 * left incomplete here: each member still types the ones it reaches.
 */
#ifndef SCE_LIBC_LIBC_INTERNAL_H
#define SCE_LIBC_LIBC_INTERNAL_H

#include <stdarg.h>
#include <reent.h>

typedef struct _Bigint _Bigint;

struct __suio;

typedef unsigned int INTERNAL_SIZE_T;

struct malloc_chunk {
    INTERNAL_SIZE_T prev_size;
    INTERNAL_SIZE_T size;
    struct malloc_chunk *fd;
    struct malloc_chunk *bk;
};

typedef struct malloc_chunk *mchunkptr;

/* the low bits of a chunk's size word: whether the chunk before it is in use */
#define PREV_INUSE 0x1
#define SIZE_BITS 0x3

/* newlib's mallinfo record; mallocr keeps the arena total in it */
struct mallinfo {
    int arena;
    int ordblks;
    int smblks;
    int hblks;
    int hblkhd;
    int usmblks;
    int fsmblks;
    int uordblks;
    int fordblks;
    int keepcost;
};

int __sread(void *cookie, char *buf, int n);
int __swrite(void *cookie, const char *buf, int n);
long __sseek(void *cookie, long offset, int whence);
int __sclose(void *cookie);
void __sinit(Reent *s);
void __smakebuf(Fil *fp);
int __srefill(Fil *fp);
int __swsetup(Fil *fp);
int __sfvwrite(Fil *fp, struct __suio *uio);
int __submore(Fil *fp);
char *__sccl(char *tab, char *fmt);
int __svfscanf(Fil *fp, const char *fmt0, va_list ap);
int _fwalk(Reent *ptr, int (*function)());
void _cleanup_r(Reent *ptr);
int _vfprintf_r(Reent *data, Fil *fp, const char *fmt0, va_list ap);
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

/* newlib math.h's HUGE_VAL, the +infinity double s_infconst.c defines; the
   public math.h does not carry it */
union __dmath {
    unsigned int i[2];
    double d;
};

extern const union __dmath __infinity[];

#define HUGE_VAL (__infinity[0].d)

extern struct malloc_chunk *__malloc_av_[];
extern unsigned long __malloc_trim_threshold;
extern unsigned long __malloc_top_pad;
extern char *__malloc_sbrk_base;
extern struct mallinfo __malloc_current_mallinfo;
void __malloc_lock(Reent *ptr);
void __malloc_unlock(Reent *ptr);
int _malloc_trim_r(Reent *reent_ptr, unsigned int pad);

/* libkernl's semaphore the malloc lock waits on; its archive
   defines it */
extern int __sce_sema_id;

#endif /* SCE_LIBC_LIBC_INTERNAL_H */

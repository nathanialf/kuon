/*
 * sce/libc_internal.h  (derived name: the file name is ours)
 *
 * newlib's declarations that are not in its public headers (its own
 * stdio/local.h and fvwrite.h): the stream primitives the stdio
 * members share.
 */
#ifndef SCE_LIBC_LIBC_INTERNAL_H
#define SCE_LIBC_LIBC_INTERNAL_H

#include <stdarg.h>
#include <reent.h>

/* newlib's fvwrite.h: the pieces of a gathered write */
struct __siov {
    const void *iov_base; /* 0x0 */
    int iov_len;          /* 0x4 */
};

struct __suio {
    struct __siov *uio_iov; /* 0x0 */
    int uio_iovcnt;         /* 0x4 */
    int uio_resid;          /* 0x8 */
};

/* newlib's local.h */
#define CHECK_INIT(fp)                                                                             \
    do {                                                                                           \
        if ((fp)->data == 0)                                                                       \
            (fp)->data = _REENT;                                                                   \
        if (!(fp)->data->sdidinit)                                                                 \
            __sinit((fp)->data);                                                                   \
    } while (0)

/* whether the stream has an ungetc buffer, and its release */
#define HASUB(fp) ((fp)->ub.base != 0)
#define FREEUB(fp)                                                                                 \
    {                                                                                              \
        if ((fp)->ub.base != (fp)->ubuf)                                                           \
            _free_r((fp)->data, (fp)->ub.base);                                                    \
        (fp)->ub.base = 0;                                                                         \
    }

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

/* newlib math.h's HUGE_VAL, the +infinity double s_infconst.c defines; the
   public math.h does not carry it */
union __dmath {
    unsigned int i[2];
    double d;
};

extern const union __dmath __infinity[];

#define HUGE_VAL (__infinity[0].d)

/* libkernl's semaphore the malloc lock waits on; its archive
   defines it */
extern int __sce_sema_id;

#endif /* SCE_LIBC_LIBC_INTERNAL_H */

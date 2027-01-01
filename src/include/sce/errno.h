/*
 * sce/errno.h
 *
 * newlib's system-call layer keeps its error code in the global errno
 * (src/sce/libc/reent/sbrkr.c defines it) and hands out its address through
 * __errno.
 */
#ifndef SCE_LIBC_ERRNO_H
#define SCE_LIBC_ERRNO_H

#define ENOMEM 12
#define ERANGE 34

extern int errno;
int *__errno(void);

#endif /* SCE_LIBC_ERRNO_H */

/*
 * sce/stdio.h
 *
 * The library's declarations, under the public name of the header for them
 * (stdio.h).  Nothing here is copied from an SDK header.
 */
#ifndef SCE_LIBC_STDIO_H
#define SCE_LIBC_STDIO_H

#include <stdarg.h>

#define BUFSIZ 1024
#define EOF (-1)

#define SEEK_END 2

struct Fil; /* reent.h's stream record */

int printf(const char *fmt, ...);
int sprintf(char *str, const char *fmt, ...);
int sscanf(const char *str, const char *fmt, ...);
int vfprintf(struct Fil *fp, const char *fmt0, va_list ap);
int vsnprintf(char *str, unsigned int size, const char *fmt, va_list ap);
int vsprintf(char *str, const char *fmt, va_list ap);
int fflush(struct Fil *fp);
int fiprintf(struct Fil *fp, const char *fmt, ...);
int vfiprintf(struct Fil *fp, const char *fmt0, va_list ap);
int fread(char *dst, int size, int count, struct Fil *s);
int ungetc(int c, struct Fil *fp);

#endif /* SCE_LIBC_STDIO_H */

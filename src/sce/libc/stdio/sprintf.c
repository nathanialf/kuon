/* libc.a member sprintf.o */
#include <stdarg.h>
#include <stdio.h>
#include <reent.h>

#define __SWR 0x0008
#define __SSTR 0x0200 /* the stream is a string */
#define INT_MAX 0x7fffffff

int _sprintf_r(Reent *ptr, char *str, const char *fmt, ...)
{
    int ret;
    va_list ap;
    Fil f;

    f.flags = __SWR | __SSTR;
    f.bf.base = f.p = (unsigned char *)str;
    f.bf.size = f.w = INT_MAX;
    f.data = ptr;
    va_start(ap, fmt);
    ret = vfprintf(&f, fmt, ap);
    va_end(ap);
    *f.p = 0;
    return ret;
}

int sprintf(char *str, const char *fmt, ...)
{
    int ret;
    va_list ap;
    Fil f;

    f.flags = __SWR | __SSTR;
    f.bf.base = f.p = (unsigned char *)str;
    f.bf.size = f.w = INT_MAX;
    f.data = _impure_ptr;
    va_start(ap, fmt);
    ret = vfprintf(&f, fmt, ap);
    va_end(ap);
    *f.p = 0;
    return ret;
}

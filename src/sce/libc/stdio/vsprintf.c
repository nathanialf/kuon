/* libc.a member vsprintf.o */
#include <stdarg.h>
#include <stdio.h>
#include <reent.h>

#define __SWR 0x0008
#define __SSTR 0x0200 /* the stream is a string */
#define INT_MAX 0x7fffffff

int vsprintf(char *str, const char *fmt, va_list ap)
{
    int ret;
    Fil f;

    f.flags = __SWR | __SSTR;
    f.bf.base = f.p = (unsigned char *)str;
    f.bf.size = f.w = INT_MAX;
    f.data = _impure_ptr;
    ret = vfprintf(&f, fmt, ap);
    *f.p = 0;
    return ret;
}

int _vsprintf_r(Reent *ptr, char *str, const char *fmt, va_list ap)
{
    int ret;
    Fil f;

    f.flags = __SWR | __SSTR;
    f.bf.base = f.p = (unsigned char *)str;
    f.bf.size = f.w = INT_MAX;
    f.data = ptr;
    ret = vfprintf(&f, fmt, ap);
    *f.p = 0;
    return ret;
}

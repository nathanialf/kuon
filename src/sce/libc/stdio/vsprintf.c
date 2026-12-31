/* libc.a member vsprintf.o */
#include <stdarg.h>
#include <stdio.h>
#include <reent.h>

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

int vsprintf_r(Reent *ptr, char *str, const char *fmt, va_list ap)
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

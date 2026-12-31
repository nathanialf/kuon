/* libc.a member vsnprintf.o */
#include <stdarg.h>
#include <stdio.h>
#include <reent.h>

int vsnprintf(char *str, unsigned int size, const char *fmt, va_list ap)
{
    int ret;
    Fil f;

    f.flags = __SWR | __SSTR;
    f.bf.base = f.p = (unsigned char *)str;
    f.bf.size = f.w = (size > 0 ? size - 1 : 0);
    f.data = _impure_ptr;
    ret = vfprintf(&f, fmt, ap);
    if (size > 0)
        *f.p = 0;
    return ret;
}

int vsnprintf_r(Reent *ptr, char *str, unsigned int size, const char *fmt, va_list ap)
{
    int ret;
    Fil f;

    f.flags = __SWR | __SSTR;
    f.bf.base = f.p = (unsigned char *)str;
    f.bf.size = f.w = (size > 0 ? size - 1 : 0);
    f.data = ptr;
    ret = vfprintf(&f, fmt, ap);
    if (size > 0)
        *f.p = 0;
    return ret;
}

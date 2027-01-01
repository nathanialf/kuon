/* libc.a member printf.o */
#include <stdarg.h>
#include <stdio.h>
#include <reent.h>
#include <libc_internal.h>

int _printf_r(Reent *ptr, const char *fmt, ...)
{
    int ret;
    va_list ap;

    va_start(ap, fmt);
    ret = _vfprintf_r(ptr, ptr->out, fmt, ap);
    va_end(ap);
    return ret;
}

int printf(const char *fmt, ...)
{
    int ret;
    va_list ap;

    va_start(ap, fmt);
    _impure_ptr->out->data = _impure_ptr;
    ret = vfprintf(_impure_ptr->out, fmt, ap);
    va_end(ap);
    return ret;
}

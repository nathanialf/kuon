/* libc.a member sscanf.o */
#include <stdarg.h>
#include <string.h>
#include <reent.h>
#include <libc_internal.h>
#include <stdio.h>

static int eofread(void *cookie, char *buf, int len)
{
    return 0;
}

int sscanf(const char *str, const char *fmt, ...)
{
    Fil f;
    va_list ap;
    int ret;

    f.flags = __SRD;
    f.bf.base = f.p = (unsigned char *)str;
    f.bf.size = f.r = strlen(str);
    f.read = eofread;
    f.ub.base = 0;
    f.lb.base = 0;
    f.data = _impure_ptr;
    va_start(ap, fmt);
    ret = __svfscanf(&f, fmt, ap);
    va_end(ap);
    return ret;
}

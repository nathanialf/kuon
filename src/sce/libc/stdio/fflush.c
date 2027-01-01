/* libc.a member fflush.o */
#include <reent.h>
#include <libc_internal.h>
#include <stdio.h>

int fflush(Fil *fp)
{
    unsigned char *p;
    int n, t;

    if (fp == 0) {
        return _fwalk(_impure_ptr, fflush);
    }
    CHECK_INIT(fp);
    /* newlib spells the flags word and the write count with one variable t */
    t = fp->flags;
    if ((t & __SWR) == 0 || (p = fp->bf.base) == 0) {
        return 0;
    }
    n = fp->p - p;
    fp->p = p;
    fp->w = (t & (__SLBF | __SNBF)) ? 0 : fp->bf.size;
    for (; n > 0; n -= t, p += t) {
        if ((t = (*fp->write)(fp->cookie, (char *)p, n)) <= 0) {
            fp->flags |= __SERR;
            return EOF;
        }
    }
    return 0;
}

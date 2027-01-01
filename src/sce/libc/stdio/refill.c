/* libc.a member refill.o */
#include <reent.h>
#include <stdlib.h>
#include <libc_internal.h>
#include <stdio.h>

static int lflush(Fil *fp)
{
    if ((fp->flags & (__SLBF | __SWR)) == (__SLBF | __SWR))
        return fflush(fp);
    return 0;
}

int __srefill(Fil *fp)
{
    CHECK_INIT(fp);

    fp->r = 0;

    if (fp->flags & __SEOF)
        return EOF;

    if ((fp->flags & __SRD) == 0) {
        if ((fp->flags & __SRW) == 0)
            return EOF;
        if (fp->flags & __SWR) {
            if (fflush(fp))
                return EOF;
            fp->flags &= ~__SWR;
            fp->w = 0;
            fp->lbfsize = 0;
        }
        fp->flags |= __SRD;
    } else {
        if (HASUB(fp)) {
            FREEUB(fp);
            if ((fp->r = fp->ur) != 0) {
                fp->p = fp->up;
                return 0;
            }
        }
    }

    if (fp->bf.base == 0)
        __smakebuf(fp);

    if (fp->flags & (__SLBF | __SNBF))
        _fwalk(fp->data, lflush);
    fp->p = fp->bf.base;
    fp->r = (*fp->read)(fp->cookie, (char *)fp->p, fp->bf.size);
    fp->flags &= ~__SMOD;
    if (fp->r <= 0) {
        if (fp->r == 0)
            fp->flags |= __SEOF;
        else {
            fp->r = 0;
            fp->flags |= __SERR;
        }
        return EOF;
    }
    return 0;
}

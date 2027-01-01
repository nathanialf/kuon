/* libc.a member wsetup.o */
#include <reent.h>
#include <stdlib.h>
#include <libc_internal.h>
#include <stdio.h>

int __swsetup(Fil *fp)
{
    CHECK_INIT(fp);

    if ((fp->flags & __SWR) == 0) {
        if ((fp->flags & __SRW) == 0) {
            return EOF;
        }
        if (fp->flags & __SRD) {
            if (HASUB(fp)) {
                FREEUB(fp);
            }
            fp->flags &= ~(__SRD | __SEOF);
            fp->r = 0;
            fp->p = fp->bf.base;
        }
        fp->flags |= __SWR;
    }

    if (fp->bf.base == 0) {
        __smakebuf(fp);
    }
    if (fp->flags & __SLBF) {
        fp->w = 0;
        fp->lbfsize = -fp->bf.size;
    } else {
        fp->w = (fp->flags & __SNBF) ? 0 : fp->bf.size;
    }
    return 0;
}

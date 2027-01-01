/* libc.a member ungetc.o */
#include <string.h>
#include <reent.h>
#include <libc_internal.h>
#include <stdio.h>
#include <stdlib.h>

int __submore(Fil *fp)
{
    int i;
    unsigned char *p;

    if (fp->ub.base == fp->ubuf) {
        p = (unsigned char *)_malloc_r(fp->data, BUFSIZ);
        if (p == 0)
            return -1;
        fp->ub.base = p;
        fp->ub.size = BUFSIZ;
        p += BUFSIZ - sizeof(fp->ubuf);
        for (i = sizeof(fp->ubuf); --i >= 0;)
            p[i] = fp->ubuf[i];
        fp->p = p;
        return 0;
    }
    i = fp->ub.size;
    p = (unsigned char *)_realloc_r(fp->data, fp->ub.base, i << 1);
    if (p == 0)
        return -1;
    memcpy(p + i, p, i);
    fp->p = p + i;
    fp->ub.base = p;
    fp->ub.size = i << 1;
    return 0;
}

int ungetc(int c, Fil *fp)
{
    if (c == EOF)
        return EOF;
    CHECK_INIT(fp);
    fp->flags &= ~__SEOF;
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
    }
    c = (unsigned char)c;
    if (HASUB(fp)) {
        if (fp->r >= fp->ub.size && __submore(fp))
            return EOF;
        *--fp->p = c;
        fp->r += 1;
        return c;
    }
    if (fp->bf.base != 0 && fp->p > fp->bf.base && fp->p[-1] == c) {
        fp->p -= 1;
        fp->r += 1;
        return c;
    }
    fp->ur = fp->r;
    fp->up = fp->p;
    fp->ub.base = fp->ubuf;
    fp->ub.size = sizeof(fp->ubuf);
    fp->ubuf[2] = c;
    fp->p = &fp->ubuf[2];
    fp->r = 1;
    return c;
}

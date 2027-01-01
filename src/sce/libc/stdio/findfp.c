/* libc.a member findfp.o */
#include <stdlib.h>
#include <string.h>
#include <reent.h>
#include <libc_internal.h>
#include <stdio.h>
#include <errno.h>

static void std(Fil *fp, int flags, int file, Reent *data)
{
    fp->p = 0;
    fp->r = 0;
    fp->w = 0;
    fp->flags = flags;
    fp->file = file;
    fp->bf.base = 0;
    fp->bf.size = 0;
    fp->lbfsize = 0;
    fp->cookie = fp;
    fp->read = __sread;
    fp->write = __swrite;
    fp->seek = __sseek;
    fp->close = __sclose;
    fp->data = data;
}

Glue *__sfmoreglue(Reent *d, int n)
{
    Glue *g;
    Fil *p;

    g = (Glue *)_malloc_r(d, sizeof(Glue) + n * sizeof(Fil));
    if (g == 0) {
        return 0;
    }
    p = (Fil *)(g + 1);
    g->next = 0;
    g->niobs = n;
    g->iobs = p;
    memset(p, 0, n * sizeof(Fil));
    return g;
}

#define NDYNAMIC 4

Fil *__sfp(Reent *d)
{
    Fil *fp;
    int n;
    Glue *g;

    if (!d->sdidinit) {
        __sinit(d);
    }

    for (g = &d->glue;; g = g->next) {
        for (fp = g->iobs, n = g->niobs; --n >= 0; fp++) {
            if (fp->flags == 0) {
                goto found;
            }
        }
        if (g->next == 0 && (g->next = __sfmoreglue(d, NDYNAMIC)) == 0) {
            break;
        }
    }
    d->err = ENOMEM;
    return 0;

found:
    fp->flags = 1;
    fp->file = -1;
    fp->data = d;
    fp->p = 0;
    fp->w = 0;
    fp->r = 0;
    fp->bf.base = 0;
    fp->bf.size = 0;
    fp->lbfsize = 0;
    fp->ub.base = 0;
    fp->ub.size = 0;
    fp->lb.base = 0;
    fp->lb.size = 0;
    return fp;
}

void _cleanup_r(Reent *ptr)
{
    _fwalk(ptr, fflush);
}

void _cleanup(void)
{
    _cleanup_r(_impure_ptr);
}

void __sinit(Reent *s)
{
    s->cleanup = _cleanup_r;
    s->sdidinit = 1;
    std(&s->sf[0], __SRD, 0, s);
    std(&s->sf[1], __SWR | __SLBF, 1, s);
    std(&s->sf[2], __SWR | __SNBF, 2, s);
    s->glue.next = 0;
    s->glue.niobs = 3;
    s->glue.iobs = &s->sf[0];
}

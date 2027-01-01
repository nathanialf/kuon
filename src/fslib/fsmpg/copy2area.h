/*
 * src/fslib/fsmpg/copy2area.h
 *
 * An address's uncached view, and copy2area, which copies the two runs ps0, ps1
 * into the two areas pd0, pd1 as one run into one area; nothing is copied when
 * they do not fit.  The file and function names are derived.
 */

#ifndef COPY2AREA_H
#define COPY2AREA_H

#include "sce/string.h"

/* the uncached accelerated view of an address */
static void *UNCACHED(int addr)
{
    return (void *)((addr & 0x0fffffff) | 0x20000000);
}

static unsigned int copy2area(char *pd0, int d0, char *pd1, int d1, char *ps0, int s0, char *ps1,
                              int s1)
{
    if (d0 + d1 < s0 + s1) {
        return 0;
    }
    if (s0 >= d0) {
        memcpy(pd0, ps0, d0);
        memcpy(pd1, ps0 + d0, s0 - d0);
        memcpy(pd1 + s0 - d0, ps1, s1);
    } else if (s1 >= d0 - s0) {
        memcpy(pd0, ps0, s0);
        memcpy(pd0 + s0, ps1, d0 - s0);
        memcpy(pd1, ps1 + d0 - s0, s1 - (d0 - s0));
    } else {
        memcpy(pd0, ps0, s0);
        memcpy(pd0 + s0, ps1, s1);
    }
    return s0 + s1;
}

#endif /* COPY2AREA_H */

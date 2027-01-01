/* libc.a member mbtowc_r.o */
#include <stdlib.h>
#include <string.h>
#include <reent.h>

int _mbtowc_r(struct Reent *r, int *pwc, const char *s, int n, int *state)
{
    int dummy;
    unsigned char *t = (unsigned char *)s;

    if (pwc == 0)
        pwc = &dummy;
    if (s == 0)
        return 0;
    if (n == 0)
        return -1;
    *pwc = *t;
    return *t != 0;
}

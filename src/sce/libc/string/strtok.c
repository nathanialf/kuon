/* libc.a member strtok.o */
#include <stdlib.h>
#include <string.h>
#include <reent.h>

char *strtok(char *s, const char *delim)
{
    return strtok_r(s, delim, &_impure_ptr->strtok_last);
}

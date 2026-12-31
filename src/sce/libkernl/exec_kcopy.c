/* libkernl.a: the copy routine SetArg hands the kernel */
#include <libkernl_internal.h>

/* copies bytes */
int exec_kCopy(unsigned char *dest, unsigned char *src, unsigned int size)
{
    unsigned int i;

    for (i = 0; i < size; i++) {
        *dest++ = *src++;
    }
    return 0;
}

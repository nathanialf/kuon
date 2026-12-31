/* libkernl.a: the copy routine InitTLBFunctions hands the kernel */
#include <libkernl_internal.h>

/* copies whole words */
int FUN_001161f0(unsigned int *dest, unsigned int *src, unsigned int size)
{
    unsigned int i;

    for (i = 0; i < size / 4; i++) {
        *dest++ = *src++;
    }
    return 0;
}

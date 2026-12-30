/* libkernl.a: the copy routine FUN_00116e70 hands the kernel */
#include <libkernl_internal.h>

/* copies bytes */
int FUN_00116e30(unsigned char *dest, unsigned char *src, unsigned int size)
{
    unsigned int i;

    for (i = 0; i < size; i++) {
        *dest++ = *src++;
    }
    return 0;
}

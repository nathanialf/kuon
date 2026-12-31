/* libkernl.a: the two routines InitSystemCallTableAddress hands the kernel */
#include <libkernl_internal.h>

/* copies whole words */
int initsys_kCopy(unsigned int *dest, unsigned int *src, unsigned int size)
{
    unsigned int i;

    for (i = 0; i < size / 4; i++) {
        *dest++ = *src++;
    }
    return 0;
}

/* finds a word; answers its address, or 0 */
unsigned int *kFindAddress(unsigned int *start, unsigned int *end, unsigned int value)
{
    while (*start != value && start < end) {
        start++;
    }
    return start < end ? start : 0;
}

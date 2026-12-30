/* libkernl.a: the two routines FUN_00116b38 hands the kernel */
#include <libkernl_internal.h>

/* copies whole words */
int FUN_00116a78(unsigned int *dest, unsigned int *src, unsigned int size)
{
    unsigned int i;

    for (i = 0; i < size / 4; i++) {
        *dest++ = *src++;
    }
    return 0;
}

/* finds a word; answers its address, or 0 */
unsigned int *FUN_00116ab0(unsigned int *start, unsigned int *end, unsigned int value)
{
    while (*start != value && start < end) {
        start++;
    }
    return start < end ? start : 0;
}

/* libkernl.a */
#include <libkernl_internal.h>

/* writes one of the TLB entries a program may use */
int FUN_00116340(int index, unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1)
{
    if ((unsigned int)(index - 13) >= 35) {
        return -1;
    }
    return SetTLBEntry(index, mask, hi, lo0, lo1);
}

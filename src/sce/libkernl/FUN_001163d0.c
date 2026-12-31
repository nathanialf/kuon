/* libkernl.a */
#include <eekernel.h>
#include <libkernl_internal.h>

/* sets the TLB up for the memory the console has: the tables below for 32
   megabytes, the kernel's own for any other size */
int InitTLB(void)
{
    if (GetMemorySize() == 32 * 1024 * 1024) {
        return InitTLB32MB();
    }
    return _InitTLB();
}

/* libkernl.a */
#include <eekernel.h>
#include <libkernl_internal.h>

/* sets the TLB up for the memory the console has: the tables below for 32
   megabytes, the kernel's own for any other size */
int FUN_001163d0(void)
{
    if (FUN_0010ddc0() == 32 * 1024 * 1024) {
        return FUN_00116410();
    }
    return FUN_0010ddd0();
}

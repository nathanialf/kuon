/* libkernl.a */
#include <eekernel.h>
#include <libkernl_internal.h>

int D_00225410 = 0;   /* the allocator's lock waits on it (libc, mlock.o) */
static int sema1 = 0; /* derived name */

/* creates two semaphores, each free */
void supplement_crt0(void)
{
    struct SemaParam param0;
    struct SemaParam param1;

    param0.maxCount = 1;
    param0.initCount = 1;
    param1.maxCount = 1;
    param1.initCount = 1;
    D_00225410 = CreateSema(&param0);
    sema1 = CreateSema(&param1);
}

int FUN_00116a58(void)
{
    return sema1;
}

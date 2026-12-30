/* libkernl.a */
#include <eekernel.h>
#include <libkernl_internal.h>

int __sce_sema_id = 0; /* the allocator's lock waits on it (libc, mlock.o) */
int __sce_eh_sema_id = 0;

/* creates two semaphores, each free */
void supplement_crt0(void)
{
    struct SemaParam param0;
    struct SemaParam param1;

    param0.maxCount = 1;
    param0.initCount = 1;
    param1.maxCount = 1;
    param1.initCount = 1;
    __sce_sema_id = CreateSema(&param0);
    __sce_eh_sema_id = CreateSema(&param1);
}

int __sceKernlGetEhSemaId(void)
{
    return __sce_eh_sema_id;
}

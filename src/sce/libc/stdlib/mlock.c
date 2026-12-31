/* libc.a member mlock.o: the allocator's lock is a kernel semaphore the
 * holding thread may take again; only the outermost unlock signals it. */
#include <eekernel.h>
#include <reent.h>
#include <libc_internal.h>

static int __malloc_lock_owner = -1;
static int call_count = 0;

void __malloc_lock(Reent *ptr)
{
    int id = GetThreadId();

    if (__malloc_lock_owner == id) {
        call_count++;
    } else {
        WaitSema(__sce_sema_id);
        __malloc_lock_owner = id;
        call_count++;
    }
}

void __malloc_unlock(Reent *ptr)
{
    if (--call_count == 0) {
        __malloc_lock_owner = -1;
        SignalSema(__sce_sema_id);
    }
}

/* libc.a member mlock.o: the allocator's lock is a kernel semaphore the
 * holding thread may take again; only the outermost unlock signals it. */
#include <eekernel.h>
#include <reent.h>
#include <libc_internal.h>

static int lock_owner = -1; /* derived name */
static int lock_count = 0;  /* derived name */

void __malloc_lock(Reent *ptr)
{
    int id = GetThreadId();

    if (lock_owner == id) {
        lock_count++;
    } else {
        WaitSema(D_00225410);
        lock_owner = id;
        lock_count++;
    }
}

void __malloc_unlock(Reent *ptr)
{
    if (--lock_count == 0) {
        lock_owner = -1;
        SignalSema(D_00225410);
    }
}

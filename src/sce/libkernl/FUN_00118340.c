/* libkernl.a */
#include <eekernel.h>
#include <libkernl_timer.h>

/* sets or clears a counter's alarm */
int FUN_00118340(int id, unsigned long target, TimerHandler handler, void *arg)
{
    int eie;
    int ret;

    eie = DIntr();
    ret = FUN_00118248(id, target, handler, arg);
    if (eie) {
        EIntr();
    }
    return ret;
}

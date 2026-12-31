/* libkernl.a */
#include <eekernel.h>
#include <libkernl_timer.h>

/* sets or clears a counter's alarm */
int SetTimerHandler(int id, unsigned long target, TimerHandler handler, void *arg)
{
    int eie;
    int ret;

    eie = DIntr();
    ret = iSetTimerHandler(id, target, handler, arg);
    if (eie) {
        EIntr();
    }
    return ret;
}

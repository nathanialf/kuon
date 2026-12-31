/* libkernl.a(thread.o): rotating a ready queue from an interrupt handler */
#include <eekernel.h>
#include <libkernl_internal.h>
#include <thread_internal.h>

int iRotateThreadReadyQueue(int priority)
{
    int i;

    if (priority < 0 || priority >= 128 || topId == 0) {
        return -1;
    }
    i = topArg.widx & 0x1FF;
    topArg.widx = i + 1;
    topArg.ent[i].code = 1;
    topArg.ent[i].id = priority;
    iSignalSema(topSema);
    return priority;
}

/* libkernl.a(thread.o) */
#include <eekernel.h>
#include <libkernl_internal.h>
#include <thread_internal.h>

static void topThread(void *arg)
{
    KernEventRing *ring = (KernEventRing *)arg;
    int i;

    while (1) {
        WaitSema(topSema);
        i = ring->ridx & 0x1FF;
        ring->ridx = i + 1;
        switch (ring->ent[i].code) {
        case 0:
            WakeupThread(ring->ent[i].id);
            break;
        case 1:
            RotateThreadReadyQueue(ring->ent[i].id);
            break;
        case 2:
            SuspendThread(ring->ent[i].id);
            break;
        default:
            kprintf("## internel error in libkernl.a!\n");
            break;
        }
    }
}

int topId = 0;

/* The link's small-data base, which no header declares */
extern char _gp[];

int InitThread(void)
{
    /* the thread's, 16-byte aligned as CreateThread requires */
    static char stack[0x400] __attribute__((aligned(16)));
    struct ThreadParam th;
    struct SemaParam sm;
    int tid;

    if (topId > 0) {
        return -1;
    }

    sm.maxCount = 0xFF;
    sm.initCount = 0;
    topSema = CreateSema(&sm);
    if (topSema < 0) {
        return -1;
    }

    th.entry = topThread;
    th.stack = stack;
    th.stackSize = 0x400;
    th.gpReg = _gp;
    th.initPriority = 0;
    tid = CreateThread(&th);
    topId = tid;
    if (tid < 0) {
        DeleteSema(topSema);
        return -1;
    }

    topArg.ridx = 0;
    topArg.widx = 0;
    StartThread(tid, &topArg);
    ChangeThreadPriority(GetThreadId(), 1);
    return topId;
}

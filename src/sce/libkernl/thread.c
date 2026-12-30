/* libkernl.a(thread.o) */
#include <eekernel.h>
#include <libkernl_internal.h>

typedef struct { /* field names derived */
    unsigned char code;
    unsigned char id;
} KernEvent; /* derived name */

typedef struct { /* field names derived */
    int ridx;
    int widx;
    KernEvent ent[512];
} KernEventRing; /* derived name */

/* the semaphore that wakes the kernel event thread and the ring of events
   the interrupt-side calls post to it */
static int topSema;

static KernEventRing topArg;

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

/* the kernel event thread's id, zero until InitThread creates it */
static int topId = 0;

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

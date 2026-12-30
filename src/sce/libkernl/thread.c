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

/* the kernel event thread's stack (16-byte aligned, as CreateThread
   requires), the semaphore that wakes it and the ring of events the
   interrupt-side calls post to it */
static char kernEventStack[0x400] __attribute__((aligned(16))); /* derived name */

static int kernEventSema; /* derived name */

static KernEventRing kernEventRing; /* derived name */

void topThread(void *arg)
{
    KernEventRing *ring = (KernEventRing *)arg;
    int i;

    while (1) {
        WaitSema(kernEventSema);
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

/* the kernel event thread's id, zero until InitKernEvent creates it */
static int kernEventThreadId = 0; /* derived name */

/* The link's small-data base, which no header declares */
extern char _gp[];

int InitThread(void)
{
    struct ThreadParam th;
    struct SemaParam sm;
    int tid;

    if (kernEventThreadId > 0) {
        return -1;
    }

    sm.maxCount = 0xFF;
    sm.initCount = 0;
    kernEventSema = CreateSema(&sm);
    if (kernEventSema < 0) {
        return -1;
    }

    th.entry = topThread;
    th.stack = kernEventStack;
    th.stackSize = 0x400;
    th.gpReg = _gp;
    th.initPriority = 0;
    tid = CreateThread(&th);
    kernEventThreadId = tid;
    if (tid < 0) {
        DeleteSema(kernEventSema);
        return -1;
    }

    kernEventRing.ridx = 0;
    kernEventRing.widx = 0;
    StartThread(tid, &kernEventRing);
    ChangeThreadPriority(GetThreadId(), 1);
    return kernEventThreadId;
}

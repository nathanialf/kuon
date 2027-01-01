/* libkernl.a(thread.o): the thread calls an interrupt handler cannot make on
   the running thread, which a thread of the library's own makes for it, and
   DelayThread */
#include <eekernel.h>
#include <libkernl_internal.h>
#include <libkernl_timer.h>

/* COP0 Status ($12), bit 16 = interrupts enabled */
#define STATUS_EIE 0x10000 /* derived name */

typedef struct { /* field names derived */
    unsigned char code;
    unsigned char id;
} KernEvent; /* derived name */

typedef struct { /* field names derived */
    int ridx;
    int widx;
    KernEvent ent[512];
} KernEventRing; /* derived name */

static long _DelayThreadHandler(int id, unsigned long target, unsigned long now, void *arg,
                                void *addr);

/* the kernel event thread's id, zero until InitThread creates it */
static int topId = 0;

/* the semaphore that wakes it and the ring of events the interrupt-side
   calls post to it */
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

/* The link's small-data base, which no header declares */
extern char _gp[];

int InitThread(void)
{
    /* the thread's, 16-byte aligned as CreateThread requires */
    static char stack[1024] __attribute__((aligned(16)));
    struct ThreadParam th;
    struct SemaParam sm;
    int tid;

    if (topId > 0) {
        return -1;
    }

    sm.maxCount = 255;
    sm.initCount = 0;
    topSema = CreateSema(&sm);
    if (topSema < 0) {
        return -1;
    }

    th.entry = topThread;
    th.stack = stack;
    th.stackSize = 1024;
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

/* each asks for the running thread with call 47, GetThreadId, by the number an
   interrupt handler uses, and posts an event only when the thread is that one */
int iWakeupThread(int id)
{
    int tid;
    int i;

    __asm__ __volatile__("li $3, -47\n\tsyscall\n\tmove %0, $2" : "=r"(tid));
    if (tid != id) {
        return _iWakeupThread(id);
    }
    if (tid < 0 || tid >= 256 || topId == 0) {
        return -1;
    }
    i = topArg.widx & 0x1FF;
    topArg.widx = i + 1;
    topArg.ent[i].code = 0;
    topArg.ent[i].id = tid;
    iSignalSema(topSema);
    return tid;
}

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

int iSuspendThread(int id)
{
    int tid;
    int i;

    __asm__ __volatile__("li $3, -47\n\tsyscall\n\tmove %0, $2" : "=r"(tid));
    if (tid != id) {
        return _iSuspendThread(id);
    }
    if (tid < 0 || tid >= 256 || topId == 0) {
        return -1;
    }
    i = topArg.widx & 0x1FF;
    topArg.widx = i + 1;
    topArg.ent[i].code = 2;
    topArg.ent[i].id = tid;
    iSignalSema(topSema);
    return tid;
}

/* puts the calling thread to sleep for usec microseconds */
int DelayThread(unsigned int usec)
{
    struct SemaParam param;
    int st;
    int sema;
    int alarm;

    __asm__ __volatile__("mfc0 %0, $12" : "=r"(st));
    if ((st & STATUS_EIE) == 0) {
        return TIMER_ERROR_INTR_OFF;
    }
    param.maxCount = 1;
    param.initCount = 0;
    param.option = (unsigned int)"DelayThread";
    sema = CreateSema(&param);
    if (sema < 0) {
        return TIMER_ERROR_NO_SEMA;
    }
    alarm = SetTimerAlarm(TimerUSec2BusClock(0, usec), _DelayThreadHandler, (void *)sema);
    if (alarm < 0) {
        DeleteSema(sema);
        return alarm;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return 0;
}

/* the alarm's handler: arg is the semaphore the sleeping thread waits on */
static long _DelayThreadHandler(int id, unsigned long target, unsigned long now, void *arg,
                                void *addr)
{
    iSignalSema((int)arg);
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
    return 0;
}

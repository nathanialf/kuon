/* libkernl.a: the counters */
#include <eekernel.h>
#include <libkernl_timer.h>

/* the parts of a counter's handle */
#define COUNTER(id) ((TimerCounter *)(((unsigned int)(id) >> 10) << 6))
#define COUNTER_ID(id) ((id) & 0x3FF)

/* allocates a counter and answers its handle */
int iAllocTimerCounter(void)
{
    TimerCounter *p;

    p = g_Timer.free;
    if (p == 0) {
        return TIMER_ERROR_NO_FREE;
    }
    g_Timer.free = p->next;
    g_Timer.used++;
    p->handler = 0;
    p->flags = 0;
    p->total = 0;
    g_Timer.lastId++;
    p->id = ((g_Timer.lastId << 1) & 0x3FE) | 1;
    return ((int)p << 4) | p->id;
}

int AllocTimerCounter(void)
{
    int eie;
    int id;

    eie = DIntr();
    id = iAllocTimerCounter();
    if (eie) {
        EIntr();
    }
    return id;
}

/* frees a counter */
int iFreeTimerCounter(int id)
{
    TimerCounter *p;

    p = COUNTER(id);
    if (id < 0 || COUNTER_ID(id) != p->id) {
        return TIMER_ERROR_BAD_ID;
    }
    if (g_Timer.current == id) {
        return TIMER_ERROR_BUSY;
    }
    if (p->flags & TIMER_ALARM) {
        UnlinkAlarm(p);
    }
    p->id = 0;
    p->flags = 0;
    p->next = g_Timer.free;
    g_Timer.free = p;
    g_Timer.used--;
    return 0;
}

int FreeTimerCounter(int id)
{
    int eie;
    int ret;

    eie = DIntr();
    ret = iFreeTimerCounter(id);
    if (eie) {
        EIntr();
    }
    return ret;
}

/* answers how many counters are allocated and how many are left */
int iGetTimerUsedUnusedCounters(int *used, int *left)
{
    if (g_Timer.intcId < 0) {
        return TIMER_ERROR_NOT_INIT;
    }
    if (used != 0) {
        *used = g_Timer.used;
    }
    if (left != 0) {
        *left = TIMER_COUNTERS - g_Timer.used;
    }
    return 0;
}

int GetTimerUsedUnusedCounters(int *used, int *left)
{
    int eie;
    int ret;

    eie = DIntr();
    ret = iGetTimerUsedUnusedCounters(used, left);
    if (eie) {
        EIntr();
    }
    return ret;
}

/* starts a counter; answers 1 if it was running */
int iStartTimerCounter(int id)
{
    TimerCounter *p;
    unsigned long now;

    p = COUNTER(id);
    if (id < 0 || COUNTER_ID(id) != p->id) {
        return TIMER_ERROR_BAD_ID;
    }
    if (g_Timer.current == id) {
        return TIMER_ERROR_BUSY;
    }
    if (p->flags & TIMER_RUNNING) {
        return 1;
    }
    now = iGetTimerSystemTime();
    p->start = now;
    p->flags |= TIMER_RUNNING;
    if (p->flags & TIMER_ALARM) {
        InsertAlarm(p);
        SetNextComp(now);
    }
    return 0;
}

int StartTimerCounter(int id)
{
    int eie;
    int ret;

    eie = DIntr();
    ret = iStartTimerCounter(id);
    if (eie) {
        EIntr();
    }
    return ret;
}

/* stops a counter; answers 0 if it was stopped */
int iStopTimerCounter(int id)
{
    TimerCounter *p;
    unsigned long now;

    p = COUNTER(id);
    if (id < 0 || COUNTER_ID(id) != p->id) {
        return TIMER_ERROR_BAD_ID;
    }
    if (g_Timer.current == id) {
        return TIMER_ERROR_BUSY;
    }
    if ((p->flags & TIMER_RUNNING) == 0) {
        return 0;
    }
    now = iGetTimerSystemTime();
    p->total += now - p->start;
    p->flags &= ~TIMER_RUNNING;
    if (p->flags & TIMER_ALARM) {
        UnlinkAlarm(p);
        SetNextComp(now);
    }
    return 1;
}

int StopTimerCounter(int id)
{
    int eie;
    int ret;

    eie = DIntr();
    ret = iStopTimerCounter(id);
    if (eie) {
        EIntr();
    }
    return ret;
}

/* sets a counter's count; answers what it was */
long SetTimerCount(int id, unsigned long total)
{
    TimerCounter *p;
    unsigned long old;
    unsigned long now;
    int eie;

    p = COUNTER(id);
    eie = DIntr();
    if (id < 0 || COUNTER_ID(id) != p->id || g_Timer.current == id) {
        if (eie) {
            EIntr();
        }
        return -1;
    }
    old = p->total;
    if (p->flags & TIMER_RUNNING) {
        now = iGetTimerSystemTime();
        old += now - p->start;
        p->start = now;
        p->total = total;
    } else {
        p->total = total;
    }
    if (eie) {
        EIntr();
    }
    return old;
}

/* answers the timer's time at a running counter's zero */
long iGetTimerBaseTime(int id)
{
    TimerCounter *p;

    p = COUNTER(id);
    if (id < 0 || COUNTER_ID(id) != p->id) {
        return -1;
    }
    if (p->flags & TIMER_RUNNING) {
        return p->start - p->total;
    }
    return 0;
}

long GetTimerBaseTime(int id)
{
    int eie;
    long ret;

    eie = DIntr();
    ret = iGetTimerBaseTime(id);
    if (eie) {
        EIntr();
    }
    return ret;
}

/* answers a counter's count */
long iGetTimerCount(int id)
{
    TimerCounter *p;
    unsigned long count;

    p = COUNTER(id);
    if (id < 0 || COUNTER_ID(id) != p->id) {
        return -1;
    }
    count = p->total;
    if (p->flags & TIMER_RUNNING) {
        count += iGetTimerSystemTime() - p->start;
    }
    return count;
}

long GetTimerCount(int id)
{
    int eie;
    long ret;

    eie = DIntr();
    ret = iGetTimerCount(id);
    if (eie) {
        EIntr();
    }
    return ret;
}

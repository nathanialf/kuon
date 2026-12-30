/* libkernl.a: the counters */
#include <eekernel.h>
#include <libkernl_timer.h>

/* the parts of a counter's handle */
#define COUNTER(id) ((TimerCounter *)(((unsigned int)(id) >> 10) << 6))
#define COUNTER_ID(id) ((id) & 0x3FF)

/* allocates a counter and answers its handle */
int FUN_00117bb0(void)
{
    TimerCounter *p;

    p = D_00226388.free;
    if (p == 0) {
        return TIMER_ERROR_NO_FREE;
    }
    D_00226388.free = p->next;
    D_00226388.used++;
    p->handler = 0;
    p->flags = 0;
    p->total = 0;
    D_00226388.lastId++;
    p->id = ((D_00226388.lastId << 1) & 0x3FE) | 1;
    return ((int)p << 4) | p->id;
}

int FUN_00117c20(void)
{
    int eie;
    int id;

    eie = DIntr();
    id = FUN_00117bb0();
    if (eie) {
        EIntr();
    }
    return id;
}

/* frees a counter */
int FUN_00117c68(int id)
{
    TimerCounter *p;

    p = COUNTER(id);
    if (id < 0 || COUNTER_ID(id) != p->id) {
        return TIMER_ERROR_BAD_ID;
    }
    if (D_00226388.current == id) {
        return TIMER_ERROR_BUSY;
    }
    if (p->flags & TIMER_ALARM) {
        FUN_00117808(p);
    }
    p->id = 0;
    p->flags = 0;
    p->next = D_00226388.free;
    D_00226388.free = p;
    D_00226388.used--;
    return 0;
}

int FUN_00117d08(int id)
{
    int eie;
    int ret;

    eie = DIntr();
    ret = FUN_00117c68(id);
    if (eie) {
        EIntr();
    }
    return ret;
}

/* answers how many counters are allocated and how many are left */
int FUN_00117d58(int *used, int *left)
{
    if (D_00226388.intcId < 0) {
        return TIMER_ERROR_NOT_INIT;
    }
    if (used != 0) {
        *used = D_00226388.used;
    }
    if (left != 0) {
        *left = TIMER_COUNTERS - D_00226388.used;
    }
    return 0;
}

int FUN_00117da8(int *used, int *left)
{
    int eie;
    int ret;

    eie = DIntr();
    ret = FUN_00117d58(used, left);
    if (eie) {
        EIntr();
    }
    return ret;
}

/* starts a counter; answers 1 if it was running */
int FUN_00117e08(int id)
{
    TimerCounter *p;
    unsigned long now;

    p = COUNTER(id);
    if (id < 0 || COUNTER_ID(id) != p->id) {
        return TIMER_ERROR_BAD_ID;
    }
    if (D_00226388.current == id) {
        return TIMER_ERROR_BUSY;
    }
    if (p->flags & TIMER_RUNNING) {
        return 1;
    }
    now = FUN_00117ae0();
    p->start = now;
    p->flags |= TIMER_RUNNING;
    if (p->flags & TIMER_ALARM) {
        FUN_00117780(p);
        FUN_001175f0(now);
    }
    return 0;
}

int FUN_00117eb8(int id)
{
    int eie;
    int ret;

    eie = DIntr();
    ret = FUN_00117e08(id);
    if (eie) {
        EIntr();
    }
    return ret;
}

/* stops a counter; answers 0 if it was stopped */
int FUN_00117f08(int id)
{
    TimerCounter *p;
    unsigned long now;

    p = COUNTER(id);
    if (id < 0 || COUNTER_ID(id) != p->id) {
        return TIMER_ERROR_BAD_ID;
    }
    if (D_00226388.current == id) {
        return TIMER_ERROR_BUSY;
    }
    if ((p->flags & TIMER_RUNNING) == 0) {
        return 0;
    }
    now = FUN_00117ae0();
    p->total += now - p->start;
    p->flags &= ~TIMER_RUNNING;
    if (p->flags & TIMER_ALARM) {
        FUN_00117808(p);
        FUN_001175f0(now);
    }
    return 1;
}

int FUN_00117fd0(int id)
{
    int eie;
    int ret;

    eie = DIntr();
    ret = FUN_00117f08(id);
    if (eie) {
        EIntr();
    }
    return ret;
}

/* sets a counter's count; answers what it was */
long FUN_00118020(int id, unsigned long total)
{
    TimerCounter *p;
    unsigned long old;
    unsigned long now;
    int eie;

    p = COUNTER(id);
    eie = DIntr();
    if (id < 0 || COUNTER_ID(id) != p->id || D_00226388.current == id) {
        if (eie) {
            EIntr();
        }
        return -1;
    }
    old = p->total;
    if (p->flags & TIMER_RUNNING) {
        now = FUN_00117ae0();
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
long FUN_001180f0(int id)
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

long FUN_00118138(int id)
{
    int eie;
    long ret;

    eie = DIntr();
    ret = FUN_001180f0(id);
    if (eie) {
        EIntr();
    }
    return ret;
}

/* answers a counter's count */
long FUN_00118188(int id)
{
    TimerCounter *p;
    unsigned long count;

    p = COUNTER(id);
    if (id < 0 || COUNTER_ID(id) != p->id) {
        return -1;
    }
    count = p->total;
    if (p->flags & TIMER_RUNNING) {
        count += FUN_00117ae0() - p->start;
    }
    return count;
}

long FUN_001181f8(int id)
{
    int eie;
    long ret;

    eie = DIntr();
    ret = FUN_00118188(id);
    if (eie) {
        EIntr();
    }
    return ret;
}

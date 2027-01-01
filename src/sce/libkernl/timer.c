/* libkernl.a(timer.o): timer 2, and the software counters and their alarms
   on it */
#include <eekernel.h>
#include <eeregs.h>
#include <string.h>
#include <libkernl_timer.h>

/* the EE interrupt timer 2 raises */
#define INTC_TIM2 11 /* derived name */

/* T2_MODE: the clock select, then count enable, compare and overflow
   interrupt enables, and the compare and overflow flags, which writing a 1
   clears */
#define T_MODE_CLKS 0x3   /* derived name */
#define T_MODE_CUE 0x80   /* derived name */
#define T_MODE_CMPE 0x100 /* derived name */
#define T_MODE_OVFE 0x200 /* derived name */
#define T_MODE_EQUF 0x400 /* derived name */
#define T_MODE_OVFF 0x800 /* derived name */

/* the uncached mirror of timer 2's registers */
#define T2_COUNT_UNCACHED 0xB0001000 /* derived name */
#define T2_MODE_UNCACHED 0xB0001010  /* derived name */
#define T2_COMP_UNCACHED 0xB0001020  /* derived name */

/* COP0 Status ($12) */
#define STATUS_EXL 0x2     /* derived name */
#define STATUS_ERL 0x4     /* derived name */
#define STATUS_EIE 0x10000 /* derived name */

/* alarms nearer to each other than this many clocks (200 microseconds) are
   served by one interrupt */
#define ALARM_SLACK 29491 /* derived name */

/* the shortest time from one alarm of a counter to its next, 100
   microseconds */
#define ALARM_SHORTEST 14745 /* derived name */

/* the clocks from now to a counter's alarm */
#define ALARM_TIME(p) ((p)->target + (p)->start - (p)->total) /* derived name */

/* a counter's handle, and the parts of one */
#define COUNTER_HANDLE(p) (((int)(p) << 4) | (p)->id)                   /* derived name */
#define COUNTER(id) ((TimerCounter *)(((unsigned int)(id) >> 10) << 6)) /* derived name */
#define COUNTER_ID(id) ((id) & 0x3FF)                                   /* derived name */

static void SetNextComp(unsigned long now);
static void InsertAlarm(TimerCounter *counter);
static TimerCounter *UnlinkAlarm(TimerCounter *counter);
static int cbTimerHandler(int cause, void *arg, void *addr);

static TimerControl g_Timer = {0, -1, 1, 0, 0, 0, -1};

static TimerCounter g_CounterBuf[TIMER_COUNTERS];

/* writes a register with the interrupts off, and turns them back on by an
   exception return to the caller, which clears ERL */
void SetT2(unsigned int addr, int value)
{
    int eie;
    int st;

    __asm__ __volatile__("mfc0 %0, $12" : "=r"(eie));
    eie &= STATUS_EIE;
    if (eie) {
        do {
            __asm__ __volatile__("di\n\tsync.p\n\tmfc0 %0, $12" : "=r"(st));
            st &= STATUS_EIE;
        } while (st);
    }
    __asm__ __volatile__("mfc0 %0, $12" : "=r"(st));
    __asm__ __volatile__("sync.p");
    st |= STATUS_ERL | STATUS_EXL;
    st ^= STATUS_EXL;
    st |= eie;
    __asm__ __volatile__("mtc0 %0, $12" : : "r"(st));
    __asm__ __volatile__("sync.p");
    __asm__ __volatile__(".set noreorder\n"
                         "sw %1, 0(%0)\n"
                         "mtc0 $31, $30\n"
                         "sync.p\n"
                         "eret\n"
                         ".set reorder"
                         :
                         : "r"(addr), "r"(value));
}

void SetT2_COUNT(int value)
{
    SetT2(T2_COUNT_UNCACHED, value);
}

void SetT2_MODE(int value)
{
    SetT2(T2_MODE_UNCACHED, value);
}

void SetT2_COMP(int value)
{
    SetT2(T2_COMP_UNCACHED, value);
}

/* takes timer 2 over, counting at the clock select given */
int InitTimer(int clock)
{
    int i;
    int eie;
    unsigned int mode;
    int id;

    if (g_Timer.intcId >= 0) {
        return TIMER_ERROR_NOT_INIT;
    }
    g_Timer.overflows = 0;
    g_Timer.used = 0;
    memset(g_CounterBuf, 0, sizeof(g_CounterBuf));
    g_Timer.free = g_CounterBuf;
    for (i = TIMER_COUNTERS - 1; i >= 0; i--) {
        g_CounterBuf[i].next = &g_CounterBuf[i + 1];
    }
    g_CounterBuf[TIMER_COUNTERS - 1].next = 0;
    _InitAlarm();
    id = AddIntcHandler2(INTC_TIM2, (void *)cbTimerHandler, 0, 0);
    if (id < 0) {
        return TIMER_ERROR_ADD_HANDLER;
    }
    g_Timer.intcId = id;
    eie = DIntr();
    mode = *T2_MODE;
    mode = (mode & ~T_MODE_CLKS) | clock;
    mode |= T_MODE_CMPE | T_MODE_OVFE;
    if ((mode & T_MODE_CUE) == 0) {
        SetT2_COUNT(0);
        mode |= T_MODE_CUE | T_MODE_EQUF | T_MODE_OVFF;
        SetT2_COMP(0xFFFF);
    }
    SetT2_MODE(mode);
    EnableIntc(INTC_TIM2);
    if (eie) {
        EIntr();
    }
    return 0;
}

/* gives timer 2 back; every counter must have been freed */
int EndTimer(void)
{
    int eie;

    if (g_Timer.intcId < 0) {
        return TIMER_ERROR_NOT_INIT;
    }
    if (g_Timer.used != 0) {
        return TIMER_ERROR_BUSY;
    }
    eie = DIntr();
    if (RemoveIntcHandler(INTC_TIM2, g_Timer.intcId) == 0) {
        DisableIntc(INTC_TIM2);
        SetT2_MODE(T_MODE_EQUF | T_MODE_OVFF);
        SetT2_COUNT(0);
    }
    g_Timer.overflows = 0;
    g_Timer.intcId = -1;
    if (eie) {
        EIntr();
    }
    return 0;
}

int GetTimerPreScaleFactor(void)
{
    if (g_Timer.intcId < 0) {
        return TIMER_ERROR_NOT_INIT;
    }
    return *T2_MODE & T_MODE_CLKS;
}

/* starts the timer; answers 1 if it was running */
int StartTimerSystemTime(void)
{
    int eie;
    unsigned int mode;

    eie = DIntr();
    mode = *T2_MODE;
    if (mode & T_MODE_CUE) {
        if (eie) {
            EIntr();
        }
        return 1;
    }
    SetT2_MODE((mode & ~(T_MODE_EQUF | T_MODE_OVFF)) | T_MODE_CUE);
    SetNextComp(iGetTimerSystemTime());
    if (eie) {
        EIntr();
    }
    return 0;
}

/* stops the timer; answers 0 if it was stopped */
int StopTimerSystemTime(void)
{
    int eie;
    unsigned int mode;

    eie = DIntr();
    mode = *T2_MODE;
    if ((mode & T_MODE_CUE) == 0) {
        if (eie) {
            EIntr();
        }
        return 0;
    }
    SetT2_MODE(mode & ~(T_MODE_CUE | T_MODE_EQUF | T_MODE_OVFF));
    if (eie) {
        EIntr();
    }
    return 1;
}

/* sets the compare register for the next alarm */
static void SetNextComp(unsigned long now)
{
    TimerCounter *p;
    unsigned long time;
    unsigned long next;
    unsigned int mode;
    int clock;

    p = g_Timer.alarms;
    if (g_Timer.current >= 0) {
        return;
    }
    mode = *T2_MODE;
    if (p == 0) {
        SetT2_COMP(0);
        SetT2_MODE(mode & ~T_MODE_OVFF);
        return;
    }
    time = ALARM_TIME(p);
    for (p = p->next; p != 0; p = p->next) {
        next = ALARM_TIME(p);
        if (next < time + ALARM_SLACK) {
            time = next;
        } else {
            break;
        }
    }
    clock = mode & T_MODE_CLKS;
    if ((long)(time - now) < ALARM_SLACK) {
        SetT2_COMP(*T2_COUNT + (int)((unsigned long)ALARM_SLACK >> (clock << 2)));
        SetT2_MODE(mode & ~T_MODE_OVFF);
        return;
    }
    SetT2_MODE(mode & ~T_MODE_OVFF);
    SetT2_COMP(time >> (clock << 2));
}

/* puts a counter in the alarm list */
static void InsertAlarm(TimerCounter *counter)
{
    TimerCounter *p;
    TimerCounter *prev;
    unsigned long time;

    time = ALARM_TIME(counter);
    prev = 0;
    for (p = g_Timer.alarms; p != 0; p = p->next) {
        if (time < ALARM_TIME(p)) {
            break;
        }
        prev = p;
    }
    counter->prev = prev;
    counter->next = p;
    if (p != 0) {
        p->prev = counter;
    }
    if (prev != 0) {
        prev->next = counter;
    } else {
        g_Timer.alarms = counter;
    }
}

/* takes a counter out of the alarm list; answers the one after it */
static TimerCounter *UnlinkAlarm(TimerCounter *counter)
{
    TimerCounter *next;

    next = counter->next;
    if (counter->prev != 0) {
        counter->prev->next = next;
    } else {
        g_Timer.alarms = next;
    }
    if (next != 0) {
        next->prev = counter->prev;
    }
    counter->prev = 0;
    return next;
}

/* the time from the count and the overflows counted; an overflow the handler
   has not seen yet is counted here */
static inline unsigned long UpdateSystemTime(void) /* derived name */
{
    unsigned int count;
    unsigned int mode;

    count = *T2_COUNT;
    mode = *T2_MODE;
    if (mode & T_MODE_OVFF) {
        g_Timer.overflows++;
        SetT2_MODE(mode & ~T_MODE_EQUF);
        count = *T2_COUNT;
    }
    return ((g_Timer.overflows << 16) | count) << ((mode & T_MODE_CLKS) << 2);
}

/* timer 2's interrupt: runs the handler of every counter whose alarm time has
   come */
static int cbTimerHandler(int cause, void *arg, void *addr)
{
    TimerCounter *p;
    TimerCounter *next;
    unsigned long time;
    unsigned long now;
    long ret;

    if (*T2_MODE & T_MODE_EQUF) {
        for (p = g_Timer.alarms; p != 0; p = next) {
            time = ALARM_TIME(p);
            now = UpdateSystemTime();
            if (now < time) {
                break;
            }
            next = UnlinkAlarm(p);
            now = now + p->total - p->start;
            g_Timer.current = COUNTER_HANDLE(p);
            __asm__ __volatile__("lw $28, %0" : : "m"(p->gp));
            ret = p->handler(COUNTER_HANDLE(p), p->target, now, p->arg, addr);
            if (ret == 0) {
                p->flags &= ~TIMER_ALARM;
            } else if (ret == -1) {
                p->id = 0;
                p->flags = 0;
                p->next = g_Timer.free;
                g_Timer.free = p;
            } else {
                if ((unsigned long)ret < ALARM_SHORTEST) {
                    ret = ALARM_SHORTEST;
                }
                p->target += ret;
                InsertAlarm(p);
            }
        }
    }
    g_Timer.current = -1;
    SetNextComp(UpdateSystemTime());
    UpdateSystemTime();
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
    return 0;
}

/* the same time without counting the overflow */
static inline unsigned long GetSystemTime(void) /* derived name */
{
    unsigned long time;

    __asm__ __volatile__(".set noreorder\n"
                         "lwu %0, 0(%1)\n"
                         "lw $8, 16(%1)\n"
                         "ld $10, %2\n"
                         "andi $9, $8, 0x800\n"
                         "beqz $9, 1f\n"
                         "li $9, 2\n"
                         "lwu %0, 0(%1)\n"
                         "daddiu $10, $10, 1\n"
                         "1:\n"
                         "andi $8, $8, 0x3\n"
                         "dsll $10, $10, 16\n"
                         "movz $9, $0, $8\n"
                         "or %0, %0, $10\n"
                         "dsllv $9, $9, $8\n"
                         "dsllv %0, %0, $9\n"
                         ".set reorder"
                         : "=&r"(time)
                         : "r"(T2_COUNT), "m"(g_Timer.overflows)
                         : "$8", "$9", "$10");
    return time;
}

unsigned long iGetTimerSystemTime(void)
{
    return GetSystemTime();
}

unsigned long GetTimerSystemTime(void)
{
    int eie;
    unsigned long time;

    eie = DIntr();
    time = GetSystemTime();
    if (eie) {
        EIntr();
    }
    return time;
}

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
    return COUNTER_HANDLE(p);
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

/* sets a counter's alarm, or clears it with no handler */
int iSetTimerHandler(int id, unsigned long target, TimerHandler handler, void *arg)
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
    p->handler = handler;
    if (handler == 0) {
        p->flags &= ~TIMER_ALARM;
    } else {
        p->target = target;
        p->flags |= TIMER_ALARM;
        __asm__ __volatile__("sw $28, %0" : "=m"(p->gp) : : "memory");
        p->arg = arg;
        if (p->flags & TIMER_RUNNING) {
            InsertAlarm(p);
        }
    }
    SetNextComp(iGetTimerSystemTime());
    return 0;
}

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

void TimerBusClock2USec(unsigned long clocks, unsigned int *sec, unsigned int *usec)
{
    unsigned int s;

    s = clocks / BUSCLK;
    if (sec != 0) {
        *sec = s;
    }
    if (usec != 0) {
        *usec = (clocks - (unsigned long)s * BUSCLK) * 1000000 / BUSCLK;
    }
}

unsigned long TimerUSec2BusClock(unsigned int sec, unsigned int usec)
{
    return (unsigned long)sec * BUSCLK + (unsigned long)usec * BUSCLK / 1000000;
}

float TimerBusClock2Freq(unsigned long clocks)
{
    return (float)BUSCLK / clocks;
}

unsigned long TimerFreq2BusClock(float hz)
{
    return (float)BUSCLK / hz;
}

/* libkernl.a: alarms, each a counter with a record that frees itself */
#include <eekernel.h>
#include <libkernl_timer.h>

/* the parts of an alarm's handle: its record's address << 4 over the low
   byte of its counter's id */
#define ALARM(id) ((AlarmRecord *)(((unsigned int)(id) >> 8) << 4))
#define ALARM_HANDLE(p, id) (((int)(p) << 4) | ((id) & 0xFE) | 1)

static AlarmRecord alarmRecords[ALARM_RECORDS] __attribute__((aligned(64))); /* derived name */

static AlarmRecord *alarmFree; /* derived name */

int _InitAlarm(void)
{
    int i;

    alarmFree = alarmRecords;
    for (i = ALARM_RECORDS - 1; i >= 0; i--) {
        alarmRecords[i].next = &alarmRecords[i + 1];
    }
    alarmRecords[ALARM_RECORDS - 1].next = 0;
    return 0;
}

static inline AlarmRecord *alloc_record(void) /* derived name */
{
    AlarmRecord *p;

    p = alarmFree;
    if (p != 0) {
        alarmFree = p->next;
    }
    return p;
}

static inline void free_record(AlarmRecord *p) /* derived name */
{
    p->next = alarmFree;
    alarmFree = p;
    p->id = 0;
}

/* the counters' handler: runs the alarm's, and frees the alarm unless that
   asked to be run again */
long AlarmHandler(int id, unsigned long target, unsigned long now, void *arg)
{
    AlarmRecord *p = arg;
    long ret;

    ret = p->handler(ALARM_HANDLE(p, id), target, now, p->arg);
    if (ret == 0) {
        free_record(p);
        return -1;
    }
    return ret;
}

int SetTimerAlarm(unsigned long clocks, TimerHandler handler, void *arg)
{
    AlarmRecord *p;
    int eie;
    int id;

    if (handler == 0) {
        return TIMER_ERROR_NO_HANDLER;
    }
    eie = DIntr();
    p = alloc_record();
    if (p == 0) {
        if (eie) {
            EIntr();
        }
        return TIMER_ERROR_NO_FREE;
    }
    id = AllocTimerCounter();
    if (id < 0) {
        free_record(p);
        if (eie) {
            EIntr();
        }
        return id;
    }
    p->handler = handler;
    p->arg = arg;
    p->id = id;
    SetTimerHandler(id, clocks, AlarmHandler, p);
    FUN_00117eb8(id);
    if (eie) {
        EIntr();
    }
    return ALARM_HANDLE(p, id);
}

int iSetTimerAlarm(unsigned long clocks, TimerHandler handler, void *arg)
{
    AlarmRecord *p;
    int id;

    if (handler == 0) {
        return TIMER_ERROR_NO_HANDLER;
    }
    p = alloc_record();
    if (p == 0) {
        return TIMER_ERROR_NO_FREE;
    }
    id = iAllocTimerCounter();
    if (id < 0) {
        free_record(p);
        return id;
    }
    p->handler = handler;
    p->arg = arg;
    p->id = id;
    iSetTimerHandler(id, clocks, AlarmHandler, p);
    iStartTimerCounter(id);
    return ALARM_HANDLE(p, id);
}

int ReleaseTimerAlarm(int id)
{
    AlarmRecord *p;
    int eie;

    p = ALARM(id);
    eie = DIntr();
    if (id < 0 || ((id ^ p->id) & 0xFF) != 0) {
        if (eie) {
            EIntr();
        }
        return TIMER_ERROR_BAD_ID;
    }
    FUN_00117d08(p->id);
    free_record(p);
    if (eie) {
        EIntr();
    }
    return 0;
}

int iReleaseTimerAlarm(int id)
{
    AlarmRecord *p;
    int ret;

    p = ALARM(id);
    if (id < 0 || ((id ^ p->id) & 0xFF) != 0) {
        return TIMER_ERROR_BAD_ID;
    }
    ret = iFreeTimerCounter(p->id);
    if (ret == 0) {
        free_record(p);
    }
    return ret;
}

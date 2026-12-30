/*
 * sce/libkernl/libkernl_timer.h  (derived name: the file name is ours)
 *
 * libkernl's software timers and alarms on the EE's timer 2 (the members
 * from 0x1172a0 to 0x118958).  A counter is a stopwatch that can carry an
 * alarm; an alarm is a counter with a record of its own.  Times are 64-bit
 * counts of the 147.456 MHz bus clock.  An entry point that DIntr guards has
 * an unguarded twin for interrupt handlers and for its own use.
 */
#ifndef SCE_LIBKERNL_LIBKERNL_TIMER_H
#define SCE_LIBKERNL_LIBKERNL_TIMER_H

/* the bus clock, the unit of every 64-bit time here */
#define BUSCLK 147456000

/* what the entry points answer with bit 31 set */
#define TIMER_ERROR_BUSY 0x80000010        /* derived name */
#define TIMER_ERROR_NO_HANDLER 0x80000016  /* derived name */
#define TIMER_ERROR_NOT_INIT 0x80008001    /* derived name */
#define TIMER_ERROR_BAD_ID 0x80008002      /* derived name */
#define TIMER_ERROR_NO_SEMA 0x80008003     /* derived name */
#define TIMER_ERROR_NO_FREE 0x80008005     /* derived name */
#define TIMER_ERROR_INTR_OFF 0x80008008    /* derived name */
#define TIMER_ERROR_ADD_HANDLER 0x80009021 /* derived name */

/* a counter's handler: run at its alarm time, it returns the clocks to the
   next one, 0 to stop the alarm, or -1 to free the counter */
typedef long (*TimerHandler)(int id, unsigned long target, unsigned long now,
                             void *arg); /* derived name */

#define TIMER_COUNTERS 128
#define TIMER_RUNNING 1 /* TimerCounter.flags, derived name */
#define TIMER_ALARM 2   /* TimerCounter.flags, derived name */

/* one counter, on its own 64-byte line: the handle an entry point is given is
   the record's address << 4 over its 10-bit id */
typedef struct TimerCounter {  /* field names derived */
    struct TimerCounter *next; /* 0x00, in the free list or the alarm list */
    struct TimerCounter *prev; /* 0x04, in the alarm list */
    volatile int id;           /* 0x08, odd while allocated; volatile: handlers free counters */
    unsigned int flags;        /* 0x0C */
    unsigned long start;       /* 0x10, the time it was last started */
    unsigned long total;       /* 0x18, the clocks counted before that */
    unsigned long target;      /* 0x20, the count its alarm is set for */
    TimerHandler handler;      /* 0x28 */
    int gp;                    /* 0x2C, the gp the handler was set under */
    void *arg;                 /* 0x30 */
} __attribute__((aligned(64))) TimerCounter; /* derived name */

/* the state of the timer interrupt, all that is shared with its handler */
typedef struct {             /* field names derived */
    unsigned long overflows; /* 0x00, of T2_COUNT, 65536 counts each */
    int intcId;              /* 0x08, the interrupt handler's id, or -1 */
    volatile int lastId;     /* 0x0C, counts the ids given out; volatile as used */
    volatile int used;       /* 0x10, counters allocated; volatile: handlers write it */
    TimerCounter *free;      /* 0x14 */
    TimerCounter *alarms;    /* 0x18, by time, soonest first */
    volatile int current;    /* 0x1C, the counter whose handler runs, or -1; volatile as used */
} TimerControl;              /* derived name */

extern TimerControl g_Timer;

typedef struct AlarmRecord {  /* field names derived */
    struct AlarmRecord *next; /* 0x00, in the free list */
    volatile int id;          /* 0x04, its counter, 0 when free; volatile: handlers free alarms */
    TimerHandler handler;     /* 0x08 */
    void *arg;                /* 0x0C */
} AlarmRecord;                /* derived name */

#define ALARM_RECORDS 64

/* writes a register that must be written with the interrupts held off */
void SetT2(unsigned int addr, int value);

void SetT2_COUNT(int value); /* T2_COUNT */
void SetT2_MODE(int value);  /* T2_MODE */
void SetT2_COMP(int value);  /* T2_COMP */
int InitTimer(int clock);
int EndTimer(void);
int GetTimerPreScaleFactor(void);
int StartTimerSystemTime(void);
int StopTimerSystemTime(void);
void SetNextComp(unsigned long now);
void InsertAlarm(TimerCounter *counter);
TimerCounter *UnlinkAlarm(TimerCounter *counter);
int cbTimerHandler(int cause);
unsigned long iGetTimerSystemTime(void);
int iAllocTimerCounter(void);
int AllocTimerCounter(void);
int iFreeTimerCounter(int id);
int FreeTimerCounter(int id);
int iGetTimerUsedUnusedCounters(int *used, int *left);
int GetTimerUsedUnusedCounters(int *used, int *left);
int iStartTimerCounter(int id);
int StartTimerCounter(int id);
int iStopTimerCounter(int id);
int StopTimerCounter(int id);
long SetTimerCount(int id, unsigned long total);
long iGetTimerBaseTime(int id);
long GetTimerBaseTime(int id);
long iGetTimerCount(int id);
long GetTimerCount(int id);
int iSetTimerHandler(int id, unsigned long target, TimerHandler handler, void *arg);
int SetTimerHandler(int id, unsigned long target, TimerHandler handler, void *arg);

void TimerBusClock2USec(unsigned long clocks, unsigned int *sec, unsigned int *usec);
unsigned long TimerUSec2BusClock(unsigned int sec, unsigned int usec);
float TimerBusClock2Freq(unsigned long clocks);
unsigned long TimerFreq2BusClock(float hz);

int _InitAlarm(void);
long AlarmHandler(int id, unsigned long target, unsigned long now, void *arg);
int SetTimerAlarm(unsigned long clocks, TimerHandler handler, void *arg);
int iSetTimerAlarm(unsigned long clocks, TimerHandler handler, void *arg);
int ReleaseTimerAlarm(int id);
int iReleaseTimerAlarm(int id);

#endif /* SCE_LIBKERNL_LIBKERNL_TIMER_H */

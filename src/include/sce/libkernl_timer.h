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
typedef struct TimerCounter {                /* field names derived */
    struct TimerCounter *next;               /* 0x00, in the free list or the alarm list */
    struct TimerCounter *prev;               /* 0x04, in the alarm list */
    int id;                                  /* 0x08, odd while the counter is allocated */
    int flags;                               /* 0x0C */
    unsigned long start;                     /* 0x10, the time it was last started */
    unsigned long total;                     /* 0x18, the clocks counted before that */
    unsigned long target;                    /* 0x20, the count its alarm is set for */
    TimerHandler handler;                    /* 0x28 */
    int gp;                                  /* 0x2C, the gp the handler was set under */
    void *arg;                               /* 0x30 */
} TimerCounter __attribute__((aligned(64))); /* derived name */

/* the state of the timer interrupt, all that is shared with its handler */
typedef struct {             /* field names derived */
    unsigned long overflows; /* 0x00, of T2_COUNT, 65536 counts each */
    int intcId;              /* 0x08, the interrupt handler's id, or -1 */
    int lastId;              /* 0x0C, counts the ids given out */
    int used;                /* 0x10, counters allocated */
    TimerCounter *free;      /* 0x14 */
    TimerCounter *alarms;    /* 0x18, by time, soonest first */
    int current;             /* 0x1C, the counter whose handler runs, or -1 */
} TimerControl;              /* derived name */

extern TimerControl D_00226388;

typedef struct AlarmRecord {  /* field names derived */
    struct AlarmRecord *next; /* 0x00, in the free list */
    int id;                   /* 0x04, its counter, 0 when the record is free */
    TimerHandler handler;     /* 0x08 */
    void *arg;                /* 0x0C */
} AlarmRecord;                /* derived name */

#define ALARM_RECORDS 64

/* writes a register that must be written with the interrupts held off */
void FUN_00117200(unsigned int addr, int value);

void FUN_00117270(int value); /* T2_COUNT */
void FUN_00117280(int value); /* T2_MODE */
void FUN_00117290(int value); /* T2_COMP */
int FUN_001172a0(int clock);
int FUN_001173f8(void);
int FUN_001174b0(void);
int FUN_001174e0(void);
int FUN_00117570(void);
void FUN_001175f0(unsigned long now);
void FUN_00117780(TimerCounter *counter);
TimerCounter *FUN_00117808(TimerCounter *counter);
int FUN_00117840(int cause);
unsigned long FUN_00117ae0(void);
int FUN_00117bb0(void);
int FUN_00117c20(void);
int FUN_00117c68(int id);
int FUN_00117d08(int id);
int FUN_00117d58(int *used, int *left);
int FUN_00117da8(int *used, int *left);
int FUN_00117e08(int id);
int FUN_00117eb8(int id);
int FUN_00117f08(int id);
int FUN_00117fd0(int id);
long FUN_00118020(int id, unsigned long total);
long FUN_001180f0(int id);
long FUN_00118138(int id);
long FUN_00118188(int id);
long FUN_001181f8(int id);
int FUN_00118248(int id, unsigned long target, TimerHandler handler, void *arg);
int FUN_00118340(int id, unsigned long target, TimerHandler handler, void *arg);

void FUN_001183c0(unsigned long clocks, unsigned int *sec, unsigned int *usec);
unsigned long FUN_00118468(unsigned int sec, unsigned int usec);
float FUN_001184d8(unsigned long clocks);
unsigned long FUN_00118530(float hz);

void FUN_00118568(void);
long FUN_001185b8(int id, unsigned long target, unsigned long now, void *arg);
int FUN_00118618(unsigned long clocks, TimerHandler handler, void *arg);
int FUN_00118748(unsigned long clocks, TimerHandler handler, void *arg);
int FUN_00118838(int id);
int FUN_001188e0(int id);

#endif /* SCE_LIBKERNL_LIBKERNL_TIMER_H */

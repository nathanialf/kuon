/* libkernl.a: timer 2 */
#include <eekernel.h>
#include <eeregs.h>
#include <string.h>
#include <libkernl_timer.h>

/* the EE interrupt timer 2 raises */
#define INTC_TIM2 11

/* T2_MODE: the clock select, then count enable, compare and overflow
   interrupt enables, and the compare and overflow flags, which writing a 1
   clears */
#define T_MODE_CLKS 0x3
#define T_MODE_CUE 0x80
#define T_MODE_CMPE 0x100
#define T_MODE_OVFE 0x200
#define T_MODE_EQUF 0x400
#define T_MODE_OVFF 0x800

/* the uncached mirror of timer 2's registers */
#define T2_COUNT_UNCACHED 0xB0001000
#define T2_MODE_UNCACHED 0xB0001010
#define T2_COMP_UNCACHED 0xB0001020

TimerControl D_00226388 = {0, -1, 1, 0, 0, 0, -1};

/* the counters are not defined here yet: _gp, which InitThread takes from
   config/symbol_addrs, lies inside them */
extern TimerCounter D_0025ddc0[TIMER_COUNTERS];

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

    if (D_00226388.intcId >= 0) {
        return TIMER_ERROR_NOT_INIT;
    }
    D_00226388.overflows = 0;
    D_00226388.used = 0;
    memset(D_0025ddc0, 0, sizeof(D_0025ddc0));
    D_00226388.free = D_0025ddc0;
    for (i = TIMER_COUNTERS - 1; i >= 0; i--) {
        D_0025ddc0[i].next = &D_0025ddc0[i + 1];
    }
    D_0025ddc0[TIMER_COUNTERS - 1].next = 0;
    _InitAlarm();
    id = FUN_0010d650(INTC_TIM2, cbTimerHandler, 0, 0);
    if (id < 0) {
        return TIMER_ERROR_ADD_HANDLER;
    }
    D_00226388.intcId = id;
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

    if (D_00226388.intcId < 0) {
        return TIMER_ERROR_NOT_INIT;
    }
    if (D_00226388.used != 0) {
        return TIMER_ERROR_BUSY;
    }
    eie = DIntr();
    if (RemoveIntcHandler(INTC_TIM2, D_00226388.intcId) == 0) {
        DisableIntc(INTC_TIM2);
        SetT2_MODE(T_MODE_EQUF | T_MODE_OVFF);
        SetT2_COUNT(0);
    }
    D_00226388.overflows = 0;
    D_00226388.intcId = -1;
    if (eie) {
        EIntr();
    }
    return 0;
}

int GetTimerPreScaleFactor(void)
{
    if (D_00226388.intcId < 0) {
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

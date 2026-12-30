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

void FUN_00117270(int value)
{
    FUN_00117200(T2_COUNT_UNCACHED, value);
}

void FUN_00117280(int value)
{
    FUN_00117200(T2_MODE_UNCACHED, value);
}

void FUN_00117290(int value)
{
    FUN_00117200(T2_COMP_UNCACHED, value);
}

/* takes timer 2 over, counting at the clock select given */
int FUN_001172a0(int clock)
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
    FUN_00118568();
    id = FUN_0010d650(INTC_TIM2, FUN_00117840, 0, 0);
    if (id < 0) {
        return TIMER_ERROR_ADD_HANDLER;
    }
    D_00226388.intcId = id;
    eie = DIntr();
    mode = *T2_MODE;
    mode = (mode & ~T_MODE_CLKS) | clock;
    mode |= T_MODE_CMPE | T_MODE_OVFE;
    if ((mode & T_MODE_CUE) == 0) {
        FUN_00117270(0);
        mode |= T_MODE_CUE | T_MODE_EQUF | T_MODE_OVFF;
        FUN_00117290(0xFFFF);
    }
    FUN_00117280(mode);
    EnableIntc(INTC_TIM2);
    if (eie) {
        EIntr();
    }
    return 0;
}

/* gives timer 2 back; every counter must have been freed */
int FUN_001173f8(void)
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
        FUN_00117280(T_MODE_EQUF | T_MODE_OVFF);
        FUN_00117270(0);
    }
    D_00226388.overflows = 0;
    D_00226388.intcId = -1;
    if (eie) {
        EIntr();
    }
    return 0;
}

int FUN_001174b0(void)
{
    if (D_00226388.intcId < 0) {
        return TIMER_ERROR_NOT_INIT;
    }
    return *T2_MODE & T_MODE_CLKS;
}

/* starts the timer; answers 1 if it was running */
int FUN_001174e0(void)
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
    FUN_00117280((mode & ~(T_MODE_EQUF | T_MODE_OVFF)) | T_MODE_CUE);
    FUN_001175f0(FUN_00117ae0());
    if (eie) {
        EIntr();
    }
    return 0;
}

/* stops the timer; answers 0 if it was stopped */
int FUN_00117570(void)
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
    FUN_00117280(mode & ~(T_MODE_CUE | T_MODE_EQUF | T_MODE_OVFF));
    if (eie) {
        EIntr();
    }
    return 1;
}

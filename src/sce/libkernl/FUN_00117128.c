/* libkernl.a */
#include <eekernel.h>
#include <eeregs.h>
#include <libkernl_internal.h>

/* T3_MODE's compare interrupt enable */
#define T_MODE_CMPE 0x100

/* the replacement code, its data, and the calls it serves */
extern unsigned int D_00225be0[464];
extern unsigned int D_00226320[10];

static SyscallEntry alarmEntries[8] = {{90, FUN_001170e0}, {91, (void *)0x80076000},
                                       {252, 0},           {254, 0},
                                       {253, 0},           {255, 0},
                                       {300, 0},           {8, 0}}; /* derived name */

/* copies replacement code for the kernel's alarm calls in and points the
   calls at it, unless an alarm is running */
void FUN_00117128(void)
{
    unsigned int i;

    if (*T3_MODE & T_MODE_CMPE) {
        return;
    }
    FUN_001170c0(alarmEntries[0].num, alarmEntries[0].func);
    FUN_001170d0((void *)0x80076000, D_00225be0, sizeof(D_00225be0));
    FUN_001170d0((void *)0x00082000, D_00226320, sizeof(D_00226320));
    FlushCache(0);
    FlushCache(2);
    FUN_001170c0(alarmEntries[1].num, alarmEntries[1].func);
    for (i = 2; i < 8; i++) {
        FUN_001170c0(alarmEntries[i].num, FUN_00117118(alarmEntries[i].num));
    }
}

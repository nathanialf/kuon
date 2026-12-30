/* libkernl.a */
#include <eekernel.h>
#include <eeregs.h>
#include <libkernl_internal.h>

/* T3_MODE's compare interrupt enable */
#define T_MODE_CMPE 0x100

/* the replacement code, its data, and the calls it serves */
extern unsigned int srcfile[464];
extern unsigned int eenull[10];

static SyscallEntry SysEntry[8] = {{90, alarm_kCopy}, {91, (void *)0x80076000},
                                   {252, 0},          {254, 0},
                                   {253, 0},          {255, 0},
                                   {300, 0},          {8, 0}};

/* copies replacement code for the kernel's alarm calls in and points the
   calls at it, unless an alarm is running */
void InitAlarm(void)
{
    unsigned int i;

    if (*T3_MODE & T_MODE_CMPE) {
        return;
    }
    alarm_setup(SysEntry[0].num, SysEntry[0].func);
    alarm_Copy((void *)0x80076000, srcfile, sizeof(srcfile));
    alarm_Copy((void *)0x00082000, eenull, sizeof(eenull));
    FlushCache(0);
    FlushCache(2);
    alarm_setup(SysEntry[1].num, SysEntry[1].func);
    for (i = 2; i < 8; i++) {
        alarm_setup(SysEntry[i].num, alarm_GetEntryAddress(SysEntry[i].num));
    }
}

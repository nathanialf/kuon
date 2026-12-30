/* libkernl.a: the library's start-up, called by crt0 */
#include <libkernl_internal.h>
#include <libkernl_timer.h>

void _InitSys(void)
{
    supplement_crt0();
    InitSystemCallTableAddress();
    InitAlarm();
    InitTimer(2);
    StartTimerSystemTime();
    InitThread();
    InitExecPS2();
    InitTLBFunctions();
    sceSifInitRebootNotify();
}

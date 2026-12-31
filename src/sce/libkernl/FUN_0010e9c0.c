/* libkernl.a */
#include <eekernel.h>
#include <libkernl_timer.h>

/* COP0 Status ($12), bit 16 = interrupts enabled */
#define STATUS_EIE 0x10000

static long delay_wakeup(int id, unsigned long target, unsigned long now, void *arg);

/* puts the calling thread to sleep for usec microseconds */
int DelayThread(unsigned int usec)
{
    struct SemaParam param;
    int st;
    int sema;
    int alarm;

    __asm__ __volatile__("mfc0 %0, $12" : "=r"(st));
    if ((st & STATUS_EIE) == 0) {
        return TIMER_ERROR_INTR_OFF;
    }
    param.maxCount = 1;
    param.initCount = 0;
    param.option = (unsigned int)"DelayThread";
    sema = CreateSema(&param);
    if (sema < 0) {
        return TIMER_ERROR_NO_SEMA;
    }
    alarm = SetTimerAlarm(TimerUSec2BusClock(0, usec), delay_wakeup, (void *)sema);
    if (alarm < 0) {
        DeleteSema(sema);
        return alarm;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return 0;
}

/* the alarm's handler: arg is the semaphore the sleeping thread waits on */
static long delay_wakeup(int id, unsigned long target, unsigned long now,
                         void *arg) /* derived name */
{
    iSignalSema((int)arg);
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
    return 0;
}

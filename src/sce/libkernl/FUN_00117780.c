/* libkernl.a: the list of counters with an alarm set */
#include <libkernl_timer.h>

/* the clocks from now to a counter's alarm */
#define ALARM_TIME(p) ((p)->target + (p)->start - (p)->total)

/* puts a counter in the alarm list */
void FUN_00117780(TimerCounter *counter)
{
    TimerCounter *p;
    TimerCounter *prev;
    unsigned long time;

    time = ALARM_TIME(counter);
    prev = 0;
    for (p = D_00226388.alarms; p != 0; p = p->next) {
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
        D_00226388.alarms = counter;
    }
}

/* takes a counter out of the alarm list; answers the one after it */
TimerCounter *FUN_00117808(TimerCounter *counter)
{
    TimerCounter *next;

    next = counter->next;
    if (counter->prev != 0) {
        counter->prev->next = next;
    } else {
        D_00226388.alarms = next;
    }
    if (next != 0) {
        next->prev = counter->prev;
    }
    counter->prev = 0;
    return next;
}

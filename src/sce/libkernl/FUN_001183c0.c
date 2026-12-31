/* libkernl.a: bus clocks to and from seconds and frequencies */
#include <libkernl_timer.h>

void TimerBusClock2USec(unsigned long clocks, unsigned int *sec, unsigned int *usec)
{
    unsigned int s;

    s = clocks / BUSCLK;
    if (sec != 0) {
        *sec = s;
    }
    if (usec != 0) {
        *usec = (clocks - (unsigned long)s * BUSCLK) * 1000000 / BUSCLK;
    }
}

unsigned long TimerUSec2BusClock(unsigned int sec, unsigned int usec)
{
    return (unsigned long)sec * BUSCLK + (unsigned long)usec * BUSCLK / 1000000;
}

float TimerBusClock2Freq(unsigned long clocks)
{
    return (float)BUSCLK / clocks;
}

unsigned long TimerFreq2BusClock(float hz)
{
    return (float)BUSCLK / hz;
}

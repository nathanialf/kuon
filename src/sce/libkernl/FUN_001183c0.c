/* libkernl.a: bus clocks to and from seconds and frequencies */
#include <libkernl_timer.h>

void FUN_001183c0(unsigned long clocks, unsigned int *sec, unsigned int *usec)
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

unsigned long FUN_00118468(unsigned int sec, unsigned int usec)
{
    return (unsigned long)sec * BUSCLK + (unsigned long)usec * BUSCLK / 1000000;
}

float FUN_001184d8(unsigned long clocks)
{
    return (float)BUSCLK / clocks;
}

unsigned long FUN_00118530(float hz)
{
    return (float)BUSCLK / hz;
}

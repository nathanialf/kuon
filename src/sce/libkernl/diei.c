/* libkernl.a(diei.o) */
#include <eekernel.h>

/* COP0 Status ($12), bit 16 = interrupts enabled */
#define STATUS_EIE 0x10000

int EIntr(void)
{
    int eie;

    __asm__ __volatile__("mfc0 %0, $12" : "=r"(eie));
    eie &= STATUS_EIE;
    __asm__ __volatile__("ei");
    return eie != 0;
}

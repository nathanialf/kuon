/* libkernl.a(diei.o): turning the interrupts off and on */
#include <eekernel.h>

/* COP0 Status ($12), bit 16 = interrupts enabled */
#define STATUS_EIE 0x10000 /* derived name */

/* each answers whether the interrupts were on */
int DIntr(void)
{
    int eie;
    int st;

    __asm__ __volatile__("mfc0 %0, $12" : "=r"(eie));
    eie &= STATUS_EIE;
    if (eie) {
        do {
            __asm__ __volatile__("di\n\tsync.p\n\tmfc0 %0, $12" : "=r"(st));
            st &= STATUS_EIE;
        } while (st);
    }
    return eie != 0;
}

int EIntr(void)
{
    int eie;

    __asm__ __volatile__("mfc0 %0, $12" : "=r"(eie));
    eie &= STATUS_EIE;
    __asm__ __volatile__("ei");
    return eie != 0;
}

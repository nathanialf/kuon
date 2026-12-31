/* libkernl.a: the performance counters. The member's name is not known. */
#include <eekernel.h>

/* COP0 Status ($12) */
#define STATUS_EXL 0x2     /* derived name */
#define STATUS_ERL 0x4     /* derived name */
#define STATUS_EIE 0x10000 /* derived name */

/* PCCR's counter enable */
#define PCCR_CTE 0x80000000 /* derived name */

/* loads the control register and both counters and starts them by an
   exception return to the caller, which clears ERL */
void scePcStart(int control, int pcr0, int pcr1)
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
    __asm__ __volatile__("mfc0 %0, $12" : "=r"(st));
    __asm__ __volatile__("sync.p");
    st |= STATUS_ERL | STATUS_EXL;
    st ^= STATUS_EXL;
    st |= eie;
    __asm__ __volatile__("mtc0 %0, $12" : : "r"(st));
    __asm__ __volatile__("sync.p");
    __asm__ __volatile__(".set noreorder\n"
                         "mtps %0, 0\n"
                         "mtpc %1, 0\n"
                         "mtpc %2, 1\n"
                         "mtc0 $31, $30\n"
                         "sync.p\n"
                         "eret\n"
                         ".set reorder"
                         :
                         : "r"(control), "r"(pcr0), "r"(pcr1));
}

void scePcStop(void)
{
    unsigned int pccr;

    __asm__ __volatile__("mfps %0, 0" : "=r"(pccr));
    __asm__ __volatile__("or %0, %0, %1\n\txor %0, %0, %1\n\tmtps %0, 0"
                         :
                         : "r"(pccr), "r"(PCCR_CTE));
}

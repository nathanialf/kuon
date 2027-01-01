/* libkernl.a(intr.o) */
#include <eekernel.h>
#include <eeregs.h>
#include <libkernl_internal.h>

int QueryIntrContext(void)
{
    int st;

    __asm__ __volatile__("mfc0 %0, $12" : "=r"(st));
    return (st & STATUS_IE) == 0;
}

int DisableIntc(int cause)
{
    int eie;
    int rv;
    __asm__ __volatile__("mfc0 %0, $12" : "=r"(eie));
    eie &= STATUS_EIE;
    if (eie) {
        DIntr();
    }
    rv = _DisableIntc(cause);
    __asm__ __volatile__("sync");
    if (eie) {
        EIntr();
    }
    return rv;
}

int EnableIntc(int cause)
{
    int eie;
    int rv;
    __asm__ __volatile__("mfc0 %0, $12" : "=r"(eie));
    eie &= STATUS_EIE;
    if (eie) {
        DIntr();
    }
    rv = _EnableIntc(cause);
    __asm__ __volatile__("sync");
    if (eie) {
        EIntr();
    }
    return rv;
}

int DisableDmac(int channel)
{
    int eie;
    int rv;
    __asm__ __volatile__("mfc0 %0, $12" : "=r"(eie));
    eie &= STATUS_EIE;
    if (eie) {
        DIntr();
    }
    rv = _DisableDmac(channel);
    __asm__ __volatile__("sync");
    if (eie) {
        EIntr();
    }
    return rv;
}

int EnableDmac(int channel)
{
    int eie;
    int rv;
    __asm__ __volatile__("mfc0 %0, $12" : "=r"(eie));
    eie &= STATUS_EIE;
    if (eie) {
        DIntr();
    }
    rv = _EnableDmac(channel);
    __asm__ __volatile__("sync");
    if (eie) {
        EIntr();
    }
    return rv;
}

int iEnableIntc(int cause)
{
    int r = _iEnableIntc(cause);
    __asm__ __volatile__("sync");
    return r;
}

int iDisableIntc(int cause)
{
    int r = _iDisableIntc(cause);
    __asm__ __volatile__("sync");
    return r;
}

int iEnableDmac(int channel)
{
    int r = _iEnableDmac(channel);
    __asm__ __volatile__("sync");
    return r;
}

int iDisableDmac(int channel)
{
    int r = _iDisableDmac(channel);
    __asm__ __volatile__("sync");
    return r;
}

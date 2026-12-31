/* libkernl.a */
#include <libkernl_internal.h>

/* COP0 Status ($12), bit 0 = IE, the interrupt enable */
#define STATUS_IE 1

int QueryIntrContext(void)
{
    int st;

    __asm__ __volatile__("mfc0 %0, $12" : "=r"(st));
    return (st & STATUS_IE) == 0;
}

/* the VU1 device functions' member, first part: whether either VU runs. The
 * two after it, which read and write VU0 memory with VU0 macro
 * instructions, are not matched. */
#include <libdev_internal.h>

int sceVuCheckBusy(void)
{
    int stat;

    __asm__ __volatile__("cfc2 %0, $29" : "=r"(stat));
    if ((stat & 0xF) == 1) {
        return 1;
    }
    if ((stat & 0xF00) == 0x100) {
        return 1;
    }
    return 0;
}

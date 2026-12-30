/* libmpeg.a, part: start the IPU's output channel into the scratchpad.  Which
 * member it belongs to is not known; 2.2 had these writes inline in _decMB0. */
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>
#include <eekernel.h>

void _startIpuOut(int addr, int size) /* derived name */
{
    int on = DIntr();

    *D3_MADR = (addr & 0x0FFFFFFF) | 0x80000000;
    *D3_QWC = size >> 4;
    *D3_CHCR = 0x100;
    if (on) {
        EIntr();
    }
}

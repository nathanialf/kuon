/* libmpeg.a(mpc.o), part: the IPU's MPEG-1 mode bit.  _waitBdecOut after it is
 * not matched. */
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>

void _ipuSetMPEG1(int on)
{
    int *reg = (int *)IPU_CTRL;
    *reg = (*reg & 0xFF7FFFFF) | (on << 23);
}

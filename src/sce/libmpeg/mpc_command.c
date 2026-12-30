/* libmpeg.a(mpc.o), part: the IPU command write.  The idle waits after it are
 * not matched. */
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>

/* whether the top of the bit buffer is stale after each IPU command, by the
 * command's opcode (cmd >> 28) */
int _isDirty[10] = {1, 1, 0, 0, 0, 1, 1, 1, 1, 1};

void _sendIpuCommand(MpegSys *p, unsigned int cmd)
{
    *IPU_CMD = cmd;
    p->isTop32dirty = _isDirty[cmd >> 28];
}

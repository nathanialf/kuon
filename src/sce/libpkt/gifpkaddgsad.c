/* libpkt.a: sceGifPkAddGsAD */
#include <libpkt.h>

void sceGifPkAddGsAD(sceGifPacket *pkt, unsigned int addr, unsigned long data) /* derived name */
{
    unsigned long *p = (unsigned long *)pkt->cur;

    *p++ = data;
    *p++ = addr;
    pkt->cur = (unsigned int *)p;
}

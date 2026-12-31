/* libpkt.a: sceGifPkRef */
#include <libpkt.h>

void sceGifPkRef(sceGifPacket *pkt, unsigned int addr, unsigned int count, unsigned int opt1,
                 unsigned int opt2, unsigned int flag) /* flag: derived name */
{
    unsigned int *p;

    sceGifPkTerminate(pkt);
    p = pkt->cur;
    *p++ = flag | 0x30000000 | count;
    p[0] = addr & 0x9FFFFFFF;
    p[1] = opt1;
    p[2] = opt2;
    pkt->cur = p + 3;
}

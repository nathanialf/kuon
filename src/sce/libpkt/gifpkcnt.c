/* libpkt.a: sceGifPkCnt */
#include <libpkt.h>

void sceGifPkCnt(sceGifPacket *pkt, unsigned int opt1, unsigned int opt2,
                 unsigned int flag) /* flag: derived name */
{
    unsigned int *p;

    pkt->dmaTag = sceGifPkTerminate(pkt);
    p = pkt->cur;
    *p++ = flag | 0x10000000;
    p[0] = 0;
    p[1] = opt1;
    p[2] = opt2;
    pkt->cur = p + 3;
}

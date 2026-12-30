/* libpkt.a: sceGifPkTerminate */
#include <libpkt.h>

unsigned int *sceGifPkTerminate(sceGifPacket *pkt) /* derived name */
{
    unsigned int *p = pkt->cur;
    unsigned int *q = pkt->dmaTag;
    while ((int)p & 0xC) {
        *p = 0;
        p++;
    }
    if (q) {
        int n = (((char *)p - (char *)q) >> 4) - 1;
        *q += n;
    }
    pkt->cur = p;
    pkt->dmaTag = 0;
    return p;
}

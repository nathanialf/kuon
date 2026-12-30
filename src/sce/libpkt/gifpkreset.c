/* libpkt.a: sceGifPkReset */
#include <libpkt.h>

unsigned int *sceGifPkReset(sceGifPacket *pkt) /* derived name */
{
    unsigned int *p = pkt->base;

    pkt->dmaTag = 0;
    pkt->cur = p;
    return p;
}

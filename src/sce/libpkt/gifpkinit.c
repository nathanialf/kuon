/* libpkt.a: sceGifPkInit */
#include <libpkt.h>

void sceGifPkInit(sceGifPacket *pkt, unsigned int *buf)
{
    pkt->base = buf;
    pkt->cur = buf;
    pkt->dmaTag = 0;
}

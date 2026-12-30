/* libpkt.a: sceGifPkInit */
#include <libpkt.h>

void sceGifPkInit(sceGifPacket *pkt, unsigned int *buf) /* derived name */
{
    pkt->base = buf;
    pkt->cur = buf;
    pkt->dmaTag = 0;
}

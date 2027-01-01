/* libpkt.a: sceGifPkReserve */
#include <libpkt.h>

unsigned int *sceGifPkReserve(sceGifPacket *pkt, int count)
{
    unsigned int *p = pkt->cur;

    pkt->cur = p + count;
    return p;
}

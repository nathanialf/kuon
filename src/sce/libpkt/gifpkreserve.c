/* libpkt.a: sceGifPkReserve */
#include <libpkt.h>

unsigned int *sceGifPkReserve(sceGifPacket *pkt, int count) /* derived name */
{
    unsigned int *p = pkt->cur;

    pkt->cur = p + count;
    return p;
}

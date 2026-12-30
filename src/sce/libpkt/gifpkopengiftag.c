/* libpkt.a: sceGifPkOpenGifTag */
#include <libpkt.h>

void sceGifPkOpenGifTag(sceGifPacket *pkt, u_long128 tag) /* derived name */
{
    unsigned int *p = pkt->cur;

    *(u_long128 *)p = tag;
    pkt->gifTag = p;
    pkt->cur = p + 4;
}

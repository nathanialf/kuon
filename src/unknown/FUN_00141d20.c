#include "sce/eeregs.h"
#include "unknown.h"

void Vu1SendProg(void)
{
    Unknown001020f8 *channel = sceDmaGetChan(1);

    channel->tagTransfer = 1;
    sceDmaSend(channel, D_0021c900);
    sceDmaSend(channel, D_0021cb10);
    sceDmaSend(channel, D_0021da90);
    sceDmaSend(channel, D_002204f0);
    sceDmaSend(channel, D_00221380);
    sceDmaSend(channel, D_00222bd0);
    sceDmaSend(channel, D_00222ee0);
    sceDmaSend(channel, D_0021f150);
    while (*D1_CHCR & 0x100) {}
}

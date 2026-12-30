#include "sce/eeregs.h"
#include "unknown.h"

void FUN_00141d20(void)
{
    Unknown001020f8 *channel = FUN_001020f8(1);

    channel->tagTransfer = 1;
    FUN_00102428(channel, D_0021c900);
    FUN_00102428(channel, D_0021cb10);
    FUN_00102428(channel, D_0021da90);
    FUN_00102428(channel, D_002204f0);
    FUN_00102428(channel, D_00221380);
    FUN_00102428(channel, D_00222bd0);
    FUN_00102428(channel, D_00222ee0);
    FUN_00102428(channel, D_0021f150);
    while (*D1_CHCR & 0x100) {}
}

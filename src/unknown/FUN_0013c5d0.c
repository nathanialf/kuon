#include "sce/eeregs.h"
#include "unknown.h"

void KickMdlPacket(void)
{
    int *packet = (int *)D_00257eb0;
    int *start;

    if (packet) {
        start = (int *)D_00425c50 + D_00257eb4 * 0x200000 / sizeof(int) / 2;
        packet[0] = 0x70000000;
        packet[1] = 0;
        packet[2] = 0;
        packet[3] = 0;
        FlushCache(0);
        while (*D1_CHCR & 0x100) {}
        *D1_QWC = 0;
        *D1_MADR = 0;
        *D1_TADR = (int)start;
        *D1_CHCR = 325;
    }
    D_00257eb4 = 1 - D_00257eb4;
    D_00257eb0 = (int *)D_00425c50 + D_00257eb4 * 0x200000 / sizeof(int) / 2;
}

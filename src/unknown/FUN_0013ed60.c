#include "unknown.h"

int *TransMapTexPacket(void *unused, int *packet, int index)
{
    if (!D_006f5c90[index]) {
        return packet;
    }
    packet[0] = 0x50000000;
    packet[1] = (int)D_006f5ca0[index];
    packet[2] = 0;
    packet[3] = 0;
    packet += 4;
    if (FUN_001a7a20()) {
        packet = MakeBloodStain(packet);
    }
    return packet;
}

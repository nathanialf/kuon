#include "unknown.h"

void ClearZBuffer(void)
{
    Unknown00257eb0Packet *packet = (Unknown00257eb0Packet *)D_00257eb0;

    packet->tag[0] = 0x10000004;
    packet->tag[1] = 0;
    packet->tag[2] = 0;
    packet->tag[3] = 0x51000004;
    packet->modeTag[0] = 1;
    packet->modeTag[1] = 0x10034000;
    packet->modeTag[2] = 14;
    packet->modeTag[3] = 0;
    packet->mode = 0x32001;
    packet->modeRegister = 71;
    packet->fillTag[0] = 2;
    packet->fillTag[1] = 0x14000000;
    packet->fillTag[2] = 4;
    packet->fillTag[3] = 0;
    packet->fill = 0x72007000;
    packet->fillRegister = 0x8e009000;
    D_00257eb0 = packet + 1;
}

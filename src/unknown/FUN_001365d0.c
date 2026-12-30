#include "unknown.h"

int *FUN_001365d0(int *packet)
{
    UnknownPacket cursor;

    cursor.word = packet;
    cursor.word[0] = 0x10000004;
    cursor.word[1] = 0;
    cursor.word[2] = 0;
    cursor.word[3] = 0x6c040008;
    cursor.quad++;
    FUN_00103ed8((cursor.matrix++)->m, D_00257b00->worldClip);
    cursor.word[0] = 0x10000004;
    cursor.word[1] = 0;
    cursor.word[2] = 0;
    cursor.word[3] = 0x6c040004;
    cursor.quad++;
    FUN_00103ed8((cursor.matrix++)->m, D_00257b00->worldScreen);
    return cursor.word;
}

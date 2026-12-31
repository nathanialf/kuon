#include "unknown.h"

int *SetCameraPacket(int *packet)
{
    UnknownPacket cursor;

    cursor.word = packet;
    cursor.word[0] = 0x10000004;
    cursor.word[1] = 0;
    cursor.word[2] = 0;
    cursor.word[3] = 0x6c040008;
    cursor.quad++;
    sceVu0CopyMatrix((cursor.matrix++)->m, D_00257b00->worldClip);
    cursor.word[0] = 0x10000004;
    cursor.word[1] = 0;
    cursor.word[2] = 0;
    cursor.word[3] = 0x6c040004;
    cursor.quad++;
    sceVu0CopyMatrix((cursor.matrix++)->m, D_00257b00->worldScreen);
    return cursor.word;
}

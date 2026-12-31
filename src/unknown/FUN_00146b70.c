#include "unknown.h"

unsigned char *fspad_PadRead(int port, int slot)
{
    return D_00782200[port * 4 + slot].data;
}
